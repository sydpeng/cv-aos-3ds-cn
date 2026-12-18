#include "types.h"
#include "m4a.h"
#include "m4a_internal.h"

/*
 * Sappy (m4a) 音频引擎 stub。
 * 原版核心在 asm/m4a0.s（软件混音器 + MIDI 播放器）。
 * 仅保留原 GBA 链接符号。3DS 游戏调用走 engine/sound.c → frontend/audio_3ds.c → port/sappy.c。
 */

/* 32x32 → 64 乘法，取高 32 位（原 m4a0.s 提供） */
u32 umul3232H32(u32 multiplier, u32 multiplicand) {
    return (u32)(((u64)multiplier * (u64)multiplicand) >> 32);
}

void SoundMain(void) {
}
void SoundMainBTM(void *ptr) {
    (void)ptr;
}
void TrackStop(struct MP2KPlayerState *player, struct MP2KTrack *track) {
    (void)player;
    (void)track;
}
void MP2KPlayerMain(struct MP2KPlayerState *p) {
    (void)p;
}
void MP2KClearChain(struct MixerSource *chan) {
    (void)chan;
}
void MPlayJumpTableCopy(void **mplayJumpTable) {
    (void)mplayJumpTable;
}
void m4aSoundVSync(void) {
}

/* MP2K 事件处理（全部 no-op） */
#define STUB_EVENT(name) \
    void name(struct MP2KPlayerState *a, struct MP2KTrack *b) { (void)a; (void)b; }

STUB_EVENT(MP2K_event_bend)
STUB_EVENT(MP2K_event_bendr)
STUB_EVENT(MP2K_event_endtie)
STUB_EVENT(MP2K_event_fine)
STUB_EVENT(MP2K_event_goto)
STUB_EVENT(MP2K_event_keysh)
STUB_EVENT(MP2K_event_lfodl)
STUB_EVENT(MP2K_event_lfos)
STUB_EVENT(MP2K_event_mod)
STUB_EVENT(MP2K_event_modt)
STUB_EVENT(MP2K_event_pan)
STUB_EVENT(MP2K_event_patt)
STUB_EVENT(MP2K_event_pend)
STUB_EVENT(MP2K_event_port)
STUB_EVENT(MP2K_event_prio)
STUB_EVENT(MP2K_event_rept)
STUB_EVENT(MP2K_event_tempo)
STUB_EVENT(MP2K_event_tune)
STUB_EVENT(MP2K_event_voice)
STUB_EVENT(MP2K_event_vol)

/* MP2K_event_nxx 是 3 参数签名 */
void MP2K_event_nxx(u8 clock, struct MP2KPlayerState *a, struct MP2KTrack *b) {
    (void)clock;
    (void)a;
    (void)b;
}

/* 音频全局缓冲（stub 尺寸，后续按真实布局调整） */
char SoundMainRAM[0x2000];
const struct MusicPlayer gMPlayTable[8];
const struct Song gSongTable[64];
