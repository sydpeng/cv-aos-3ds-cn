#include "sappy.h"
#include "constants/songs.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t data[8192];
static int16_t pcm[SAPPY_FRAMES*2];

static void put(unsigned i, unsigned v)
{
    for (int b=0;b<4;b++) data[i+b] = v >> (8*b);
}

static int frame(void)
{
    sappy_render(pcm);
    int peak = 0;
    for (unsigned i=0;i<SAPPY_FRAMES*2;i++)
        if (abs(pcm[i]) > peak) peak = abs(pcm[i]);
    return peak;
}

static void scan(const char *path)
{
    FILE *f = fopen(path, "rb");
    assert(f);
    unsigned first = 0xe0334, size = 0x4f0b14-first;
    uint8_t *raw = malloc(size);
    assert(raw && !fseek(f,first,SEEK_SET) && fread(raw,1,size,f)==size);
    fclose(f);
    assert(sappy_init(raw,first,size));
    int audible = 0, empty = 0, clipping = 0;
    for (int id = 0; id < SONG_COUNT; ++id) {
        sappy_command(AUDIO_STOP);
        unsigned before = sappy_errors();
        sappy_command(id);
        int sound = 0;
        for (int i=0; i<(id<MUS_COUNT ? 5400 : 180); ++i) {
            int peak = frame();
            sound |= peak != 0;
            clipping += peak >= 32767;
        }
        uint32_t addr;
        memcpy(&addr,raw + SAPPY_TABLE-first + id*8,4);
        assert(addr >= 0x08000000+first && addr-0x08000000-first < size);
        int tracks = raw[addr-0x08000000-first];
        if (sappy_errors()!=before || (!sound && tracks))
            printf("id=%d tracks=%d errors=%u sound=%d\n",id,tracks,sappy_errors()-before,sound);
        audible += sound;
        empty += !tracks;
    }
    printf("ids=%d audible=%d empty=%d clipped_frames=%d errors=%u\n",SONG_COUNT,audible,empty,clipping,sappy_errors());
    assert(!sappy_errors() && audible+empty == SONG_COUNT);
    free(raw);
}

int main(int argc, char **argv)
{
    const unsigned base = 0x08000000 + SAPPY_TABLE;
    put(8,base+4000);
    data[4000]=1;
    put(4004,base+4200);
    put(4008,base+4100);
    const uint8_t events[]={0xbd,0,0xbe,80,0xd5,60,110,0x86,0xb2};
    memcpy(data+4100,events,sizeof(events));
    put(4109,base+4104);
    put(4204,base+4300);
    data[4208]=255;
    data[4210]=255;
    data[4303]=64;
    put(4304,10512*1024);
    put(4312,32);
    memset(data+4316,65,16);
    memset(data+4332,190,16);
    assert(!sappy_init(NULL,0,0));
    assert(sappy_init(data,SAPPY_TABLE,sizeof(data)));
    assert(!frame());
    sappy_command(1);
    for (int i=0;i<100;i++) assert(frame());
    /* A sound effect on player 2 must not replace player 0. */
    put(16,base+4000);
    data[20]=2;
    sappy_command(1);
    int single = frame();
    sappy_command(1);
    sappy_command(2);
    assert(frame() == single*2);
    sappy_command(MUSIC_PLAYER_STOP(2));
    assert(frame() == single);
    assert(frame() == single); /* Two blocks realign the 32-sample loop. */
    sappy_command(MUSIC_PLAYER_RESUME(2));
    assert(frame() == single*2);
    sappy_command(STOP_SONG|2);
    assert(frame() == single);
    sappy_command(AUDIO_PAUSE);
    assert(!frame());
    sappy_command(AUDIO_RESUME);
    assert(frame());
    sappy_command(STOP_SONG|1);
    assert(!frame());
    sappy_command(1);
    sappy_command(SONG_MUTE);
    for (int i=0;i<170;i++) frame();
    assert(!frame() && !sappy_errors());
    /* Exercise a whole PCM block, then cross the loop and change pitch. */
    put(4312,512);
    for (unsigned i = 0; i < 512; ++i) data[4316+i] = (i%32 < 16) ? 65 : 190;
    sappy_command(1);
    assert(frame() == single);
    int16_t ref[2*SAPPY_FRAMES];
    memcpy(ref, pcm, sizeof(ref));
    for (int i=0; i<3; ++i) assert(frame() == single);
    data[4107] = 0x81;
    data[4108] = 0xc0;
    data[4109] = 96;
    data[4110] = 0x86;
    data[4111] = 0xb1;
    sappy_command(1);
    assert(frame() == single && !memcmp(ref, pcm, sizeof(ref)));
    assert(frame() && memcmp(ref, pcm, sizeof(ref)));
    assert(pcm[2*4] < 0 && ref[2*4] > 0);
    put(4312,0xffffffff);
    sappy_command(1);
    assert(!frame() && sappy_errors());
    data[4100]=0xb2;
    put(4101,base+4100);
    sappy_command(1);
    assert(!frame() && sappy_errors()==2);
    puts("Audio sequence, loop, pause, fade and bounds passed");
    if (argc==2) scan(argv[1]);
}
