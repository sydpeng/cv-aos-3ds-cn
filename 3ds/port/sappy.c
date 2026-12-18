/* AoS MP2K sequencer. ROM addresses stay offsets, including unaligned pattern links. */
#include "sappy.h"
#include "constants/songs.h"
#include <math.h>
#include <string.h>

enum { PLAYERS = 8, TRACKS = 7, VOICES = 20, FULL = 255 * 16 };
typedef struct {
    unsigned pc, stack[3];
    int depth, wait, running, key, velocity, voice, volume, pan, shift, tune;
    int bend, range, speed, delay, mod, modtype, phase, hold;
} Track;
typedef struct {
    Track tracks[TRACKS];
    unsigned bank, id, priority, count, tempo, clock;
    int paused, gain, target, step;
} Player;
typedef struct {
    Track *track;
    Player *player;
    const uint8_t *data;
    unsigned pos, frac, length, loop, rate, gate, type, duty, noise;
    unsigned step;
    int pitch64;
    int key, pitch, velocity, pan, attack, decay, sustain, release, envelope, state;
} Voice;

static Player players[PLAYERS];
static Voice voices[VOICES];
static const uint8_t *rom;
static unsigned start, bytes, errors;
static int music, paused;
static int32_t mix[SAPPY_FRAMES * 2];

static const uint8_t *read_at(unsigned p, unsigned n)
{
    if (!rom || p < start || n > bytes || p - start > bytes - n) return NULL;
    return rom + (p - start);
}

static unsigned word(const uint8_t *p)
{
    return p[0] | p[1]<<8 | p[2]<<16 | (unsigned)p[3]<<24;
}

static unsigned address(const uint8_t *p)
{
    return word(p) - 0x08000000u;
}

static int clamp(int n, int lo, int hi)
{
    return n < lo ? lo : n > hi ? hi : n;
}

static void reset(void)
{
    memset(players, 0, sizeof(players));
    memset(voices, 0, sizeof(voices));
    paused = 0;
    music = -1;
}

bool sappy_init(const uint8_t *base, unsigned offset, unsigned size)
{
    reset();
    errors = 0;
    rom = base;
    start = offset;
    bytes = size;
    return read_at(SAPPY_TABLE, SONG_COUNT * 8) != NULL;
}

unsigned sappy_errors(void) { return errors; }

static void stop(Player *p)
{
    for (int i = 0; i < VOICES; ++i)
        if (voices[i].player == p) voices[i].track = NULL;
    memset(p, 0, sizeof(*p));
}

static void play(unsigned id)
{
    const uint8_t *row = read_at(SAPPY_TABLE + id * 8, 8);
    if (!row || row[4] >= PLAYERS) { ++errors; return; }
    const uint8_t *h = read_at(address(row), 8);
    if (!h || h[0] > TRACKS || !read_at(address(row), 8 + h[0]*4)) { ++errors; return; }
    Player *p = &players[row[4]];
    if (h[0] && p->count && !p->paused && p->priority > h[2]) return;
    stop(p);
    if (!h[0]) return;
    p->id = id;
    p->priority = h[2];
    p->count = h[0];
    p->bank = address(h + 4);
    if (!read_at(p->bank, 12)) { ++errors; stop(p); return; }
    p->tempo = 150;
    p->gain = p->target = FULL;
    if (id < MUS_COUNT) music = row[4];
    for (unsigned i = 0; i < p->count; ++i) {
        Track *t = &p->tracks[i];
        t->pc = address(h + 8 + 4*i);
        t->volume = 127;
        t->velocity = 100;
        t->range = 2;
        t->speed = 22;
    }
}

void sappy_command(unsigned id)
{
    if (id < SONG_COUNT) { play(id); return; }
    if (id & STOP_SONG) {
        for (int i = 0; i < PLAYERS; ++i)
            if (players[i].id == (id & 1023)) stop(&players[i]);
    } else if (id == AUDIO_STOP) reset();
    else if (id == AUDIO_PAUSE || id == AUDIO_RESUME) paused = id == AUDIO_PAUSE;
    else if (id >= MUSIC_PLAYER_STOP(0) && id <= MUSIC_PLAYER_STOP(7))
        players[id - MUSIC_PLAYER_STOP_BASE].paused = 1;
    else if (id >= MUSIC_PLAYER_RESUME(0) && id <= MUSIC_PLAYER_RESUME(7))
        players[id - MUSIC_PLAYER_RESUME_BASE].paused = 0;
    else {
        int index = music;
        if (id >= MUSIC_PLAYER_MUTE(0) && id <= MUSIC_PLAYER_MUTE(7))
            index = id - MUSIC_PLAYER_MUTE_BASE;
        else if (id != SONG_QUIET && id != SONG_LOUD && id != SONG_MUTE) return;
        if (index < 0) return;
        Player *p = players + index;
        p->target = id == SONG_QUIET ? 144*16 : id == SONG_LOUD ? FULL : 0;
        p->step = p->target ? 60 : 25;
    }
}

static void note(Player *p, Track *t, unsigned gate)
{
    unsigned bank = p->bank + 12*t->voice;
    const uint8_t *b = read_at(bank, 12);
    if (!b) { ++errors; return; }
    int drum = b[0] & 128;
    if (drum || (b[0] & 64)) {
        if (!read_at(address(b+4), 12)) { ++errors; return; }
        const uint8_t *map = read_at(address(b + 8), 128);
        if (!drum && !map) { ++errors; return; }
        b = read_at(address(b+4) + 12*(drum ? t->key : map[t->key]), 12);
        if (!b) { ++errors; return; }
    }
    Voice v = {.track=t, .player=p, .key=t->key, .pitch=drum ? b[1] : t->key,
               .gate=gate, .velocity=t->velocity, .type=b[0]&7,
               .pan=(b[3]&128) ? (b[3]&127)-64 : 0,
               .attack=b[8], .decay=b[9], .sustain=b[10], .release=b[11]};
    if (!v.type) {
        const uint8_t *w = read_at(address(b+4), 16);
        if (!w) { ++errors; return; }
        v.length = word(w+12);
        v.loop = (w[3]&0xc0) ? word(w+8) : v.length;
        v.rate = word(w+4);
        v.data = read_at(address(b+4)+16, v.length);
        if (!v.length || !v.data || v.loop > v.length || v.rate > 96000*1024u) { ++errors; return; }
        if (b[0]&8) v.rate = 0; /* fixed-rate DirectSound */
    } else {
        v.length = 32;
        if (v.type == 3) {
            v.data = read_at(address(b+4), 16);
            if (!v.data) { ++errors; return; }
        } else if (v.type <= 2) v.duty = (unsigned[]){4,8,16,24}[b[4]&3];
        else if (v.type == 4) { v.noise = 0x7fff; v.duty = b[4]&1; }
        else { ++errors; return; }
        v.attack = b[8] ? 64/b[8] : 255;
        v.decay = 244;
        v.sustain = (b[10]&15)*17;
        v.release = b[11] ? 224 : 0;
    }
    Voice *slot = voices;
    for (int i = 0; i < VOICES; ++i) {
        Voice *a = voices+i;
        if (!a->track) { slot = a; break; }
        if (a->state > slot->state || (a->state == slot->state && a->envelope < slot->envelope))
            slot = a;
    }
    *slot = v;
}

static unsigned duration(unsigned n)
{
    static const uint8_t long_ticks[] = {28,30,32,36,40,42,44,48,52,54,56,60,64,66,68,72,76,78,80,84,88,90,92,96};
    return n <= 24 ? n : long_ticks[n-25];
}

static void tick(Player *p, Track *t)
{
    for (int i = 0; i < VOICES; ++i) {
        Voice *v = voices+i;
        if (v->track == t && v->gate && !--v->gate) v->state = 2;
    }
    if (!t->pc || (t->wait && --t->wait)) return;
    /* Corrupt or self-jumping sequences must never stall the frame loop. */
    for (int budget = 256; budget; --budget) {
        const uint8_t *s = read_at(t->pc, 5);
        if (!s) break;
        int cmd = *s;
        if (cmd < 128) cmd = t->running;
        else {
            ++t->pc;
            ++s;
            if (cmd >= 0xbd) t->running = cmd;
        }
        if (cmd < 128) break;
        if (cmd <= 0xb0) {
            t->wait = duration(cmd-128);
            if (t->wait) return;
        } else if (cmd >= 0xcf) {
            unsigned gate = duration(cmd-0xcf);
            if (*s < 128) {
                t->key = *s++; ++t->pc;
                if (*s < 128) {
                    t->velocity = *s++; ++t->pc;
                    if (*s < 128) { gate += *s; ++t->pc; }
                }
            }
            t->hold = t->delay;
            note(p,t,gate);
        } else if (cmd == 0xb1) {
            t->pc = 0;
            for (int i = 0; i < VOICES; ++i)
                if (voices[i].track == t) voices[i].state = 2;
            return;
        } else if (cmd == 0xb2 || cmd == 0xb3) {
            if (cmd == 0xb3) {
                if (t->depth == 3) break;
                t->stack[t->depth++] = t->pc+4;
            }
            t->pc = address(s);
        } else if (cmd == 0xb4) {
            if (t->depth) t->pc = t->stack[--t->depth];
        } else if (cmd == 0xce) {
            if (*s < 128) { t->key = *s; ++t->pc; }
            for (int i = 0; i < VOICES; ++i)
                if (voices[i].track == t && voices[i].key == t->key) voices[i].state = 2;
        } else {
            int a = *s;
            ++t->pc;
            switch (cmd) {
            case 0xba: break;
            case 0xbb: p->tempo = a*2; break;
            case 0xbc: t->shift = (int8_t)a; break;
            case 0xbd: t->voice = a; break;
            case 0xbe: t->volume = a; break;
            case 0xbf: t->pan = a-64; break;
            case 0xc0: t->bend = a-64; break;
            case 0xc1: t->range = a; break;
            case 0xc2: t->speed = a; break;
            case 0xc3: t->delay = a; break;
            case 0xc4: t->mod = a; break;
            case 0xc5: t->modtype = a; break;
            case 0xc8: t->tune = a-64; break;
            default: goto invalid;
            }
        }
    }
invalid:
    ++errors;
    t->pc = 0;
    for (int i = 0; i < VOICES; ++i)
        if (voices[i].track == t) voices[i].track = NULL;
}

static void mix_voice(Voice *v)
{
    Track *t = v->track;
    if (!t || v->player->paused) return;
    if (v->state == 0) {
        v->envelope += v->attack;
        if (v->envelope >= 255) { v->envelope = 255; v->state = 1; }
    } else if (v->state == 1) {
        v->envelope = clamp(v->envelope*v->decay/256, v->sustain, 255);
    } else v->envelope = v->envelope*v->release/256;
    if (!v->envelope) { v->track = NULL; return; }
    int mod = t->phase < 64 ? t->phase : t->phase < 192 ? 128-t->phase : t->phase-256;
    mod = mod*t->mod/64;
    /* Instrument and sample rate are immutable until note() replaces this voice. */
    int pitch64 = (v->pitch + t->shift)*64 + t->bend*t->range + t->tune + (t->modtype ? 0 : mod);
    if (!v->step || v->pitch64 != pitch64) {
        float key = pitch64 / 64.f;
        float freq = v->type ? 440.f*32*exp2f((key-69)/12) :
            v->rate ? (v->rate/1024.f)*exp2f((key-60)/12) : 10512.f;
        v->step = clamp((int)(fminf(freq, 200000.f)*(65536.f/SAPPY_RATE)),1,655360);
        v->pitch64 = pitch64;
    }
    unsigned step = v->step;
    int pan = clamp(t->pan + v->pan + (t->modtype == 2 ? mod : 0), -64, 64);
    int volume = clamp(t->volume + (t->modtype == 1 ? mod : 0),0,127);
    int gain = ((volume*v->velocity*v->envelope)>>12) * v->player->gain / FULL;
    int l = gain*(64-pan), r = gain*(64+pan);

    /* Keep the original per-sample path at loop boundaries and for PSG. */
    unsigned end = v->frac + step * SAPPY_FRAMES;
    if (!v->type && v->pos + (end >> 16) + 1 < v->length) {
        const int8_t *src = (const int8_t *)v->data + v->pos;
        if (step == 65536 && !v->frac) {
            for (int i = 0; i < SAPPY_FRAMES; ++i) {
                mix[2*i] += src[i]*l;
                mix[2*i+1] += src[i]*r;
            }
        } else {
            unsigned phase = v->frac;
            for (int i = 0; i < SAPPY_FRAMES; ++i, phase += step) {
                unsigned j = phase >> 16;
                int a = src[j];
                int sample = a + (((src[j+1]-a)*(int)(phase & 65535)) >> 16);
                mix[2*i] += sample*l;
                mix[2*i+1] += sample*r;
            }
        }
        v->pos += end >> 16;
        v->frac = end & 65535;
        return;
    }
    for (int i = 0; i < SAPPY_FRAMES; ++i) {
        if (v->pos >= v->length) {
            if (v->loop >= v->length) { v->track = NULL; return; }
            v->pos = v->loop + (v->pos-v->length)%(v->length-v->loop);
        }
        int sample;
        if (!v->type) {
            int a = (int8_t)v->data[v->pos];
            sample = a;
            if (v->frac) {
                unsigned next = v->pos+1;
                if (next == v->length) next = v->loop < v->length ? v->loop : v->pos;
                sample += ((int8_t)v->data[next]-a)*(int)v->frac >> 16;
            }
        } else if (v->type == 3) {
            int byte = v->data[v->pos/2];
            sample = (((v->pos&1) ? byte&15 : byte>>4)-8)*12;
        } else if (v->type == 4) {
            sample = (v->noise & 1) ? 64 : -64;
            for (unsigned n = (v->frac+step)>>16; n; --n) {
                unsigned bit = (v->noise ^ (v->noise>>1)) & 1;
                v->noise = (v->noise>>1) | (bit<<14);
                if (v->duty) v->noise = (v->noise & ~64u) | (bit<<6);
            }
        } else sample = v->pos < v->duty ? 64 : -64;
        mix[2*i] += sample*l;
        mix[2*i+1] += sample*r;
        v->frac += step;
        v->pos += v->frac >> 16;
        v->frac &= 65535;
    }
}

void sappy_render(int16_t *out)
{
    memset(mix, 0, sizeof(mix));
    if (!paused) {
        for (int j = 0; j < PLAYERS; ++j) {
            Player *p = players+j;
            if (!p->count || p->paused) continue;
            if (p->gain != p->target) {
                p->gain += clamp(p->target-p->gain,-p->step,p->step);
                if (!p->gain) { stop(p); continue; }
            }
            p->clock += p->tempo;
            while (p->clock >= 150) {
                p->clock -= 150;
                for (unsigned i = 0; i < p->count; ++i) tick(p,p->tracks+i);
            }
            int live = 0;
            for (unsigned i = 0; i < p->count; ++i) {
                Track *t = p->tracks+i;
                live |= t->pc != 0;
                if (t->hold) { --t->hold; t->phase = 0; }
                else t->phase = (t->phase+t->speed)&255;
            }
            if (!live) p->priority = 0;
        }
        for (int i = 0; i < VOICES; ++i) mix_voice(voices+i);
    }
    for (int i = 0; i < SAPPY_FRAMES*2; ++i)
        out[i] = clamp(mix[i] >> 9, -32768, 32767);
}
