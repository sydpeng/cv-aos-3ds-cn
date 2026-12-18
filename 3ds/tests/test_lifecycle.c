#include <3ds.h>
#include <assert.h>
#include "../frontend/lifecycle.h"

static aptHookCookie *active;
static unsigned held, scans, dumps, resets, exits;
static APT_HookType event = APTHOOK_ONEXIT;
static bool allowed, pending, muted, closed;
void audio_suspend(bool value) { assert(muted != value); muted = value; }
void audio_close(void) { closed = true; }

void aptHook(aptHookCookie *cookie, aptHookFn callback, void *param)
{
    assert(!active && !param);
    active = cookie;
    active->callback = callback;
}
void aptUnhook(aptHookCookie *cookie) { assert(cookie == active); active = NULL; }
void aptSetHomeAllowed(bool value) { allowed = value; }
void gfxExit(void) { assert(!active); ++exits; }
void reset_frame_timing(void) { ++resets; }
void hidScanInput(void) { assert(!pending); ++scans; }
unsigned hidKeysHeld(void) { return held; }
void debug_dump_check(void) { ++dumps; }

bool aptMainLoop(void)
{
    assert(allowed && active);
    if (pending)
    {
        unsigned before = scans;
        active->callback(event, NULL);
        if (event == APTHOOK_ONEXIT)
            return false;
        assert(scans == before && muted);
        active->callback(event == APTHOOK_ONSUSPEND ? APTHOOK_ONRESTORE : APTHOOK_ONWAKEUP, NULL);
        assert(!muted);
        pending = false;
    }
    return true;
}

int main(void)
{
    lifecycle_init();
    held = 0xFFFF;
    assert(lifecycle_read_keys() == 0x3FF && dumps == 1);
    for (int i = 0; i < 4; ++i)
    {
        event = i % 2 ? APTHOOK_ONSLEEP : APTHOOK_ONSUSPEND;
        pending = true;
        unsigned before = dumps;
        held = 0x319;
        assert(lifecycle_read_keys() == 0 && resets == i + 1u);
        assert(lifecycle_read_keys() == 0 && dumps == before);
        held = 0x12;
        assert(lifecycle_read_keys() == 2);
        held = 0x13;
        assert(lifecycle_read_keys() == 3);
        held = 0;
        assert(lifecycle_read_keys() == 0);
        held = 0x319;
        assert(lifecycle_read_keys() == 0x319 && dumps == before + 2);
    }
    const unsigned pad[] = {KEY_CPAD_RIGHT, KEY_CPAD_LEFT, KEY_CPAD_UP, KEY_CPAD_DOWN};
    for (int i = 0; i < 4; ++i) {
        held = pad[i];
        assert(lifecycle_read_keys() == (0x10 << i));
    }
    held = KEY_CPAD_UP | KEY_CPAD_RIGHT | 2;
    assert(lifecycle_read_keys() == 0x52);
    held |= KEY_DLEFT;
    assert(lifecycle_read_keys() == 0x62);
    held = KEY_CPAD_DOWN | KEY_CPAD_LEFT | KEY_DUP | 0x100;
    assert(lifecycle_read_keys() == 0x160);
    held = 0x0F000000; /* C-Stick */
    assert(lifecycle_read_keys() == 0);
    event = APTHOOK_ONSUSPEND;
    pending = true;
    held = KEY_CPAD_RIGHT;
    assert(lifecycle_read_keys() == 0);
    held = KEY_CPAD_DOWN | KEY_DLEFT | 1;
    assert(lifecycle_read_keys() == 0x21);
    held = 0;
    assert(lifecycle_read_keys() == 0);
    held = KEY_CPAD_DOWN;
    assert(lifecycle_read_keys() == 0x80);
    unsigned before = scans;
    pending = true;
    event = APTHOOK_ONEXIT;
    assert(lifecycle_read_keys() == -1 && scans == before);
    lifecycle_exit();
    assert(exits == 1 && closed && !muted);
}
