#define AOS_3DS 1
#include "gba/memory.h"
#include <stdio.h>
#include <string.h>

u8 gRom[AOS_ROM_SIZE];
_Alignas(4) u8 gRegBase[AOS_REG_SIZE];
_Alignas(4) u8 gVram[AOS_VRAM_SIZE];
_Alignas(4) u8 gPalram[AOS_PALRAM_SIZE];
_Alignas(4) u8 gOam[AOS_OAM_SIZE];

void ppu_render(void);
u32 *ppu_get_framebuffer(void);

static int failures;

static void reg16(unsigned off, u16 value) {
    memcpy(gRegBase + off, &value, sizeof(value));
}

static void reference(int bg, u32 x, u32 y) {
    unsigned off = 0x28 + (bg - 2) * 0x10;
    reg16(off, x);
    reg16(off + 2, x >> 16);
    reg16(off + 4, y);
    reg16(off + 6, y >> 16);
}

static void setup(int bg, int size, int wrap) {
    memset(gRegBase, 0, sizeof(gRegBase));
    memset(gVram, 0, sizeof(gVram));
    memset(gPalram, 0, sizeof(gPalram));
    reg16(0, (bg == 2 ? 1 : 2) | (1 << (8 + bg)));
    reg16(8 + bg * 2, (8 << 8) | (size << 14) | (wrap << 13));
    reg16(0x20 + (bg - 2) * 0x10, 256);
    reg16(0x26 + (bg - 2) * 0x10, 256);
    /* One tile with distinct columns; maps start at 0x4000. */
    for (int y = 0; y < 8; y++)
        for (int x = 0; x < 8; x++) gVram[y * 8 + x] = x + 1;
    for (u16 i = 1; i <= 8; i++) memcpy(gPalram + i * 2, &i, 2);
}

static void pixel(const char *name, int x, int y, unsigned index) {
    u32 expected = 0xFF000000u | (index << 3);
    u32 actual = ppu_get_framebuffer()[y * 240 + x];
    if (actual != expected) {
        fprintf(stderr, "%s: (%d,%d) expected %08x, got %08x\n",
                name, x, y, expected, actual);
        failures++;
    }
}

int main(void) {
    if (BG_SCREEN_ADDR_INT(28) != (uintptr_t)(gVram + 0xe000) ||
        VRAM_OBJ_ADDR != (uintptr_t)(gVram + 0x10000)) {
        fprintf(stderr, "HUD and sprite transfers must target the port VRAM buffer\n");
        return 1;
    }

    if (aos_rom_data_pointer((void *)(uintptr_t)0x0820C818) != gRom + 0x20C818 ||
        aos_rom_data_pointer(gRom + 0x20C818) != gRom + 0x20C818 ||
        aos_rom_data_pointer(NULL) != NULL) return 1;
    /* Sprite tile coordinates/size can look exactly like a GBA address. */
    extern void remap_rom_pointers(void);
    extern void *aos_rom_payload(const void *);
    u8 *part = gRom + 0x20C000;
    const u8 geometry[] = {32, 16, 32, 8};
    memcpy(part, geometry, sizeof(geometry));
    const unsigned weaponOffsets[] = {0x4F10BC, 0x4F10C0, 0x4F1178, 0x4F117C,
                                      0x4F1234, 0x4F1238, 0x4F1248, 0x4F124C};
    const u32 original = 0x081AA53C;
    for (unsigned i = 0; i < sizeof(weaponOffsets) / sizeof(*weaponOffsets); ++i)
        memcpy(gRom + weaponOffsets[i], &original, sizeof(original));
    remap_rom_pointers();
    for (unsigned i = 0; i < sizeof(weaponOffsets) / sizeof(*weaponOffsets); ++i) {
        u32 actual;
        memcpy(&actual, gRom + weaponOffsets[i], sizeof(actual));
        u32 expected = weaponOffsets[i] < 0x4F10C0 || weaponOffsets[i] >= 0x4F124C
                       ? original : (u32)(uintptr_t)(gRom + 0x1AA53C);
        if (actual != expected) return 1;
    }
    if (memcmp(aos_rom_payload(part), geometry, 4) != 0 ||
        aos_rom_payload(gVram) != gVram) return 1;
    setup(2, 0, 0);
    ppu_render();
    pixel("identity", 3, 2, 4);
    pixel("outside", 128, 0, 0);

    reference(2, 3 * 256, 0);
    ppu_render();
    pixel("translation", 0, 0, 4);

    setup(2, 0, 0);
    reg16(0x20, 128);
    reference(2, 128, 0);
    ppu_render();
    pixel("fractional scale", 1, 0, 2);
    pixel("fractional scale", 2, 0, 2);

    setup(2, 0, 0);
    reg16(0x20, 0);
    reg16(0x22, (u16)-256);
    reg16(0x24, 256);
    reg16(0x26, 0);
    reference(2, 7 * 256, 0);
    ppu_render();
    pixel("rotation", 2, 3, 5);

    setup(2, 0, 0);
    reg16(0x20, 0);
    reference(2, 3 * 256, 0);
    ppu_render();
    pixel("singular matrix still samples", 12, 4, 4);

    setup(2, 0, 0);
    reference(2, 0x0FFFFF80u, 0);
    ppu_render();
    pixel("negative fraction clipped", 0, 0, 0);
    pixel("28-bit sign extension", 1, 0, 1);
    reg16(0x0C, (8 << 8) | (1 << 13));
    ppu_render();
    pixel("negative wrap", 0, 0, 8);
    reference(2, 128 * 256 + 256, 128 * 256);
    ppu_render();
    pixel("positive wrap both axes", 0, 0, 2);

    setup(2, 0, 0);
    reference(2, 0xF0000100u, 0xA0000000u);
    ppu_render();
    pixel("unused reference bits", 0, 0, 2);

    for (int size = 0; size < 4; size++) {
        int extent = 128 << size;
        setup(2, size, 0);
        /* Distinct final map entry tests both dimensions and row stride. */
        memset(gVram + 64, 8, 64);
        gVram[0x4000 + (extent / 8) * (extent / 8) - 1] = 1;
        reference(2, (extent - 1) * 256, (extent - 1) * 256);
        ppu_render();
        pixel("map last tile", 0, 0, 8);
        pixel("map right boundary", 1, 0, 0);
        pixel("map bottom boundary", 0, 1, 0);
    }

    setup(3, 0, 0);
    reference(3, 5 * 256, 0);
    ppu_render();
    pixel("BG3 registers", 0, 0, 6);

    setup(2, 0, 0);
    gVram[0] = 0;
    ppu_render();
    pixel("transparent index", 0, 0, 0);

    setup(2, 0, 0);
    reg16(0, 1 << 12);
    for (int i = 0; i < 128; i++) gOam[i * 8 + 1] = 2;
    gOam[1] = 0x20; /* 8bpp OBJ */
    gOam[3] = 0x40; /* 16x16 */
    gOam[4] = 32;
    gVram[0x10000 + (32 + 32 + 2) * 32] = 5;
    gPalram[(256 + 5) * 2] = 5;
    ppu_render();
    pixel("8bpp 2D OBJ bottom-right tile", 8, 8, 5);
    gOam[1] = 0x23; /* Affine, double-size, identity matrix 0. */
    gOam[7] = 1;
    gOam[31] = 1;
    ppu_render();
    pixel("double-size affine OBJ center", 16, 16, 5);
    pixel("affine OBJ border", 0, 0, 0);

    setup(2, 0, 0);
    reg16(0, 1 | (1 << 10) | (1 << 12) | (1 << 15));
    reg16(0x4A, 0x3F); /* window hides BG2, outside shows all */
    gOam[1] = 0x28;
    gVram[0x10000 + (32 + 32 + 2) * 32] = 5;
    ppu_render();
    pixel("OBJ window clips BG2", 8, 8, 0);
    pixel("transparent OBJ window pixel", 9, 8, 2);
    reg16(0, 1 | (1 << 10));
    gPalram[0] = 10;
    reg16(0x50, (1 << 2) | (1 << 6) | (1 << 13));
    reg16(0x52, 0x0808);
    ppu_render();
    pixel("BG2 blended with backdrop", 3, 0, 7);

    if (failures) {
        fprintf(stderr, "%d pixel checks failed\n", failures);
        return 1;
    }
    puts("Affine PPU pixel checks passed");
    return 0;
}
