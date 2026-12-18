#pragma once
#include <stdbool.h>
#include <stddef.h>

typedef enum {
    APTHOOK_ONSUSPEND, APTHOOK_ONRESTORE, APTHOOK_ONSLEEP,
    APTHOOK_ONWAKEUP, APTHOOK_ONEXIT
} APT_HookType;
typedef void (*aptHookFn)(APT_HookType, void *);
typedef struct { aptHookFn callback; } aptHookCookie;

void aptHook(aptHookCookie *, aptHookFn, void *);
void aptUnhook(aptHookCookie *);
void aptSetHomeAllowed(bool);
bool aptMainLoop(void);
enum {
    KEY_DRIGHT = 1u << 4, KEY_DLEFT = 1u << 5, KEY_DUP = 1u << 6, KEY_DDOWN = 1u << 7,
    KEY_CPAD_RIGHT = 1u << 28, KEY_CPAD_LEFT = 1u << 29,
    KEY_CPAD_UP = 1u << 30, KEY_CPAD_DOWN = 1u << 31
};
void hidScanInput(void);
unsigned hidKeysHeld(void);
void gfxExit(void);
