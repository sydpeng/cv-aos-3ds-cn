#include <3ds.h>
#include "lifecycle.h"
#include "debug_tools.h"

static aptHookCookie cookie;
static bool resumed;
static unsigned blocked;

static void on_apt_event(APT_HookType event, void *param)
{
    (void)param;
    if (event == APTHOOK_ONRESTORE || event == APTHOOK_ONWAKEUP)
        resumed = true;
}

void lifecycle_init(void)
{
    aptHook(&cookie, on_apt_event, NULL);
    aptSetHomeAllowed(true);
}

void lifecycle_exit(void)
{
    aptUnhook(&cookie);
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
    blocked &= held;
    if (!blocked)
        debug_dump_check();
    return (held & ~blocked) & 0x03FF;
}
