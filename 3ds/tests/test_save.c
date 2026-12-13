#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "aos_memory.h"
#include "save_store.h"

u8 gSram[AOS_SRAM_SIZE];

int main(void)
{
    char dir[] = "/tmp/aos-save-XXXXXX";
    assert(mkdtemp(dir) && chdir(dir) == 0);
    assert(SaveStore_Load() == 0);
    memcpy(gSram, "CASTLEVANIA2-010", 16);
    gSram[200] = 1;
    assert(SaveStore_Commit() == 0);
    memset(gSram, 0, sizeof(gSram));
    assert(SaveStore_Load() == 0 && gSram[200] == 1);
    gSram[200] = 2;
    assert(SaveStore_Commit() == 0);
    assert(mkdir("aos.sav.tmp", 0700) == 0);
    gSram[200] = 3;
    assert(SaveStore_Commit() != 0 && gSram[200] == 2);
    assert(SaveStore_Load() == 0 && gSram[200] == 2);
    assert(truncate("aos.sav", 5) == 0);
    assert(SaveStore_Load() == 0 && gSram[200] == 1);
    assert(SaveStore_Commit() == 0);
    assert(unlink("aos.sav.bak") == 0 && truncate("aos.sav", 5) == 0);
    assert(SaveStore_Load() != 0 && SaveStore_Commit() != 0);
    assert(unlink("aos.sav") == 0);
    assert(chdir("/") == 0 && rmdir(dir) == 0);
}
