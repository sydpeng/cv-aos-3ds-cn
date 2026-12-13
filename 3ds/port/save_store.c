#include "save_store.h"
#include "aos_memory.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>

#ifndef SAVE_STORE_TEST
#define SAVE_PATH "sdmc:/aos.sav"
#else
#define SAVE_PATH "aos.sav"
#endif

static u8 previous[AOS_SRAM_SIZE];
static u8 verify[AOS_SRAM_SIZE];
static int havePrimary;
static int writable;

static int readImage(const char *path, u8 *image)
{
    FILE *file = fopen(path, "rb");
    if (!file)
        return errno == ENOENT ? 0 : -1;
    int ok = fread(image, 1, AOS_SRAM_SIZE, file) == AOS_SRAM_SIZE &&
             fgetc(file) == EOF && !ferror(file) &&
             memcmp(image, "CASTLEVANIA2-010", 16) == 0;
    fclose(file);
    return ok ? 1 : -1;
}

int SaveStore_Load(void)
{
    writable = 0;
    int state = readImage(SAVE_PATH, previous);
    havePrimary = state == 1;
    if (!havePrimary)
    {
        int backup = readImage(SAVE_PATH ".bak", previous);
        if (backup != 1)
        {
            if (state < 0 || backup < 0)
                return -1;
            memset(previous, 0, sizeof(previous));
        }
    }
    memcpy(gSram, previous, sizeof(previous));
    writable = 1;
    return 0;
}

int SaveStore_Commit(void)
{
    if (!writable)
        return -1;
    if (havePrimary && !memcmp(previous, gSram, sizeof(previous)))
        return 0;

    FILE *file = fopen(SAVE_PATH ".tmp", "wb");
    if (!file)
        goto fail;
    int ok = fwrite(gSram, 1, sizeof(previous), file) == sizeof(previous);
    if (fclose(file) != 0 || !ok || readImage(SAVE_PATH ".tmp", verify) != 1 ||
        memcmp(verify, gSram, sizeof(previous)))
        goto fail;

    // FAT does not replace an existing destination. Keep one verified image.
    if (havePrimary)
    {
        if (remove(SAVE_PATH ".bak") && errno != ENOENT)
            goto fail;
        if (rename(SAVE_PATH, SAVE_PATH ".bak"))
            goto fail;
    }
    else if (remove(SAVE_PATH) && errno != ENOENT)
        goto fail;
    if (rename(SAVE_PATH ".tmp", SAVE_PATH))
    {
        if (havePrimary && rename(SAVE_PATH ".bak", SAVE_PATH))
            havePrimary = 0;
        goto fail;
    }
    havePrimary = 1;
    memcpy(previous, gSram, sizeof(previous));
    return 0;

fail:
    remove(SAVE_PATH ".tmp");
    memcpy(gSram, previous, sizeof(previous));
    return -1;
}
