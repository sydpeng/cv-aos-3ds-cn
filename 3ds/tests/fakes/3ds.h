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
void hidScanInput(void);
unsigned hidKeysHeld(void);
void gfxExit(void);
