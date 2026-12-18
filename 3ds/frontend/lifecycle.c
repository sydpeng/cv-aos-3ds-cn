#include <3ds.h>
#include "lifecycle.h"
#include "audio_3ds.h"
#include "debug_tools.h"

static aptHookCookie cookie;
static bool resumed;
static unsigned blocked;
static const unsigned circle_pad = KEY_CPAD_RIGHT | KEY_CPAD_LEFT | KEY_CPAD_UP | KEY_CPAD_DOWN;

static unsigned map_directions(unsigned keys)
{
    /* 十字键按轴优先，另一轴仍允许摇杆组合出斜向。 */
    if (!(keys & (KEY_DRIGHT | KEY_DLEFT))) {
        if (keys & KEY_CPAD_RIGHT) keys |= KEY_DRIGHT;
        if (keys & KEY_CPAD_LEFT) keys |= KEY_DLEFT;
    }
    if (!(keys & (KEY_DUP | KEY_DDOWN))) {
        if (keys & KEY_CPAD_UP) keys |= KEY_DUP;
        if (keys & KEY_CPAD_DOWN) keys |= KEY_DDOWN;
    }
    return keys & 0x03FF;
}

static void on_apt_event(APT_HookType event, void *param)
{
    (void)param;
    if (event == APTHOOK_ONSUSPEND || event == APTHOOK_ONSLEEP)
        audio_suspend(true);
    if (event == APTHOOK_ONRESTORE || event == APTHOOK_ONWAKEUP) {
        audio_suspend(false);
        resumed = true;
    }
}

void lifecycle_init(void)
{
    aptHook(&cookie, on_apt_event, NULL);
    aptSetHomeAllowed(true);
}

void lifecycle_exit(void)
{
    aptUnhook(&cookie);
    audio_close();
    gfxExit();
}

int lifecycle_read_keys(void)
{
    /* libctru 在这里处理 HOME 和休眠，返回游戏前不推进逻辑或访问帧缓冲。 */
    if (!aptMainLoop())
        return -1;

    hidScanInput();
    unsigned held = hidKeysHeld();
    if (resumed)
    {
        resumed = false;
        reset_frame_timing();
        blocked = held;
    }

    /* 只屏蔽恢复时仍按住的键，松开后各自恢复。 */
    /* 挂起时推着摇杆，恢复后转动方向也要等到回中才放行。 */
    if ((blocked & circle_pad) && (held & circle_pad))
        blocked |= circle_pad;
    blocked &= held;
    if (!blocked)
        debug_dump_check();
    return map_directions(held & ~blocked);
}
