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
    if (BgVramOffset(gVram + 0xE800) != 0xE800 ||
        BgVramAdvance(0xE83E, 2, 0x3F) != 0xE800 ||
        BgVramAdvance(0xEFDA, 64, 0x7C0) != 0xE81A) {
        fprintf(stderr, "BG scroll commands must wrap within their screen block\n");
        return 1;
    }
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
    /* Julius 的帧表需要转换地址，帧头和像素必须按原始字节读取。 */
    const u32 juliusFrame = 0x081F42A4;
    const u8 tiles[] = {0, 4, 16, 8, 0x20, 0x10, 0x12, 8};
    memcpy(gRom + 0x119524, &juliusFrame, 4);
    memcpy(gRom + 0x1F42A4, tiles, sizeof(tiles));
    const u32 legionFrame[] = {0x10100401, 0x0861BFC0};
    memcpy(gRom + 0x1CC06C, legionFrame, sizeof(legionFrame));
    const unsigned weaponOffsets[] = {0x4F10BC, 0x4F10C0, 0x4F1178, 0x4F117C,
                                      0x4F1234, 0x4F1238, 0x4F1248, 0x4F124C};
    const u32 original = 0x081AA53C;
    for (unsigned i = 0; i < sizeof(weaponOffsets) / sizeof(*weaponOffsets); ++i)
        memcpy(gRom + weaponOffsets[i], &original, sizeof(original));
    /* 真机装备页崩溃时的第二个子页指针，后面的回调表必须保持原样。 */
    u32 equipmentMap = 0x0815E8B0, callback = 0x08048D85;
    memcpy(gRom + 0x5254A8, &equipmentMap, 4);
    memcpy(gRom + 0x5254C0, &callback, 4);
    u32 cursorPalette = 0x0820C2C0, adjacent = 0x082052D8;
    memcpy(gRom + 0x5254FC, &cursorPalette, 4);
    memcpy(gRom + 0x525500, &adjacent, 4);
    /* profile8 真机转储 15：第 4 号粒子的内嵌动画指针仍是 0x0852513C。 */
    const u32 scripts[] = {0x0852513C, 0x08525150, 0x08525160, 0x08525170, 0x08525194};
    const u32 flash = 0x085251F0, templates[] = {0x085251F8, 0x085253C0};
    const u32 inlineFrames[] = {0x00010004, 0x00000349, 0x08001234};
    memcpy(gRom + 0x52513C, inlineFrames, sizeof(inlineFrames));
    for (unsigned i = 0; i < 5; ++i)
        memcpy(gRom + 0x5251CC + 8 * i, &scripts[i], 4);
    memcpy(gRom + 0x5251F4, &flash, 4);
    memcpy(gRom + 0x525498, templates, sizeof(templates));
    const u32 archer[] = {0x081193A0, 0x081193A0, 0x081193A8};
    memcpy(gRom + 0x528610, &original, 4);
    memcpy(gRom + 0x528614, archer, sizeof(archer));
    memcpy(gRom + 0x528620, &original, 4);
    /* 在各表两侧放入看似地址的普通数据，防止扩大扫描范围。 */
    static const struct { u32 start, count; } tables[] = {
        {0x5265F8, 4}, /* LegionWalkingCorpsePoints */
        {0x5269E0, 7}, /* ConversationTextTable.lists */
        {0x526C78, 27}, /* TextWindowGfx: tiles, palette, layer */
        {0x527048, 33}, /* GolemPartPoses */
        {0x527354, 33}, /* GolemPartAngles */
        {0x52778C, 36}, /* GreatArmorPartPoses */
        {0x527B7C, 36}, /* GreatArmorPartAngles */
        {0x527C1C, 5}, /* DevilPartPoses */
        {0x527CD0, 5}, /* DevilPartAngles */
        {0x527FD8, 29}, /* CreakingSkullPartPoses */
        {0x5280B0, 29}, /* CreakingSkullPartAngles */
        {0x528148, 8}, /* StolasPartPoses */
        {0x5281A8, 8}, /* StolasPartAngles */
        {0x52844C, 22}, /* BigGolemPartPoses */
        {0x52858C, 30}, /* BigGolemPartAngles */
        {0x5286C8, 5}, /* MinotaurAxeFrames */
    };
    for (unsigned i = 0; i < sizeof(tables) / sizeof(*tables); ++i)
        for (unsigned j = 0; j < tables[i].count + 2; ++j)
            memcpy(gRom + tables[i].start - 4 + 4 * j, &original, 4);
    remap_rom_pointers();
    u32 mapped;
    memcpy(&mapped, gRom + 0x119524, 4);
    if (mapped != (u32)(uintptr_t)(gRom + 0x1F42A4) ||
        memcmp(aos_obj_frame_data(gRom + 0x1F42A4), tiles, sizeof(tiles))) return 1;
    const u8 *compressed = aos_obj_frame_data(gRom + 0x1CC06C);
    memcpy(&mapped, compressed + 4, 4);
    if (compressed[0] != 1 || mapped != (u32)(uintptr_t)(gRom + 0x61BFC0)) return 1;
    for (unsigned i = 0; i < sizeof(tables) / sizeof(*tables); ++i) {
        for (unsigned j = 0; j < tables[i].count + 2; ++j) {
            u32 offset = tables[i].start - 4 + 4 * j;
            u32 expected = j == 0 || j > tables[i].count ? original
                : (u32)(uintptr_t)(gRom + (original - 0x08000000u));
            memcpy(&mapped, gRom + offset, 4);
            if (mapped != expected) {
                fprintf(stderr, "ROM table offset %08x: %08x != %08x\n", offset, mapped, expected);
                return 1;
            }
        }
    }
    for (unsigned i = 0; i < 3; ++i) {
        memcpy(&mapped, gRom + 0x528614 + i * 4, 4);
        if (mapped != (u32)(uintptr_t)(gRom + (archer[i] - 0x08000000u))) {
            fprintf(stderr, "Skull Archer pattern %u: %08x\n", i, mapped);
            return 1;
        }
    }
    if (memcmp(gRom + 0x528610, &original, 4) ||
        memcmp(gRom + 0x528620, &original, 4)) return 1;
    for (unsigned i = 0; i < 5; ++i) {
        memcpy(&mapped, gRom + 0x5251CC + 8 * i, 4);
        if (mapped != (u32)(uintptr_t)(gRom + (scripts[i] - 0x08000000u))) {
            fprintf(stderr, "particle %u: unmapped script %08x\n", i + 4, mapped);
            return 1;
        }
    }
    if (memcmp(gRom + 0x52513C, inlineFrames, sizeof(inlineFrames))) return 1;
    memcpy(&mapped, gRom + 0x5251F4, 4);
    if (mapped != (u32)(uintptr_t)(gRom + 0x5251F0)) return 1;
    for (unsigned i = 0; i < 2; ++i) {
        memcpy(&mapped, gRom + 0x525498 + 4 * i, 4);
        if (mapped != (u32)(uintptr_t)(gRom + (templates[i] - 0x08000000u))) return 1;
    }
    memcpy(&mapped, gRom + 0x5254FC, 4);
    if (mapped != (u32)(uintptr_t)(gRom + 0x20C2C0) ||
        memcmp(gRom + 0x525500, &adjacent, 4)) return 1;
    memcpy(&mapped, gRom + 0x5254A8, 4);
    if (mapped != (u32)(uintptr_t)(gRom + 0x15E8B0) ||
        memcmp(gRom + 0x5254C0, &callback, 4)) return 1;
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

    setup(2, 0, 0);
    reg16(0, 0x0300); /* Mode 0，BG0 在 BG1 上面 */
    reg16(8, 8 << 8);
    reg16(10, (9 << 8) | 1);
    gVram[0] = 0x02;
    gVram[0x4800] = 1;
    gVram[32] = 0x44;
    ppu_render();
    pixel("opaque BG0", 0, 0, 2);
    pixel("transparent BG0", 1, 0, 4);
    reg16(0x50, 0x0241);
    reg16(0x52, 0x0808);
    ppu_render();
    pixel("BG0 over BG1 alpha", 0, 0, 3);
    reg16(0x50, 0);
    gPalram[4] = 7;
    ppu_render();
    pixel("palette refresh after alpha", 0, 0, 7);

    memset(gOam, 0, sizeof(gOam));
    for (int i = 1; i < 128; i++) gOam[i * 8 + 1] = 2;
    gOam[1] = 4; /* 半透明 OBJ */
    memset(gVram + 0x10000, 0x11, 4);
    gPalram[514] = 12;
    gPalram[0] = 2;
    gVram[1] = gVram[33] = 0;
    reg16(0, 0x1300);
    reg16(0x50, 0x0E40);
    ppu_render();
    pixel("OBJ over excluded BG0", 0, 0, 12);
    pixel("OBJ over BG1", 1, 0, 8);
    pixel("OBJ over excluded backdrop", 2, 0, 12);
    reg16(0x50, 0x2040);
    ppu_render();
    pixel("OBJ over backdrop", 2, 0, 7);

    /* 房间名横条只在 WIN0 内变暗，半透明 OBJ 取未变暗的 BG1。 */
    gVram[5] = gVram[37] = 0; /* 第二行 x=2 露出底色 */
    reg16(0, 0x3300);
    reg16(0x40, 240);
    reg16(0x44, 1);
    reg16(0x48, 0x3F);
    reg16(0x4A, 0x1F);
    reg16(0x50, 0x02FE);
    reg16(0x54, 8);
    ppu_render();
    pixel("semi uses raw BG1", 1, 0, 8);
    pixel("OBJ fade without second target", 0, 0, 6);
    pixel("backdrop outside strip", 2, 1, 2);

    reg16(0, 0x1000);
    reg16(0x50, 0);
    gOam[1] = 0;
    gOam[2] = 0xFC;
    gOam[3] = 0x71; /* x=-4，16x16，水平和垂直翻转 */
    gVram[0x10000 + 33 * 32 + 7 * 4 + 1] = 0x10;
    ppu_render();
    pixel("flipped clipped OBJ", 0, 0, 12);
    pixel("flipped transparent OBJ", 1, 0, 2);
    pixel("flipped second tile", 11, 15, 12);

    setup(2, 0, 0);
    reg16(0, 0x6200);
    reg16(10, 9 << 8);
    memset(gVram, 0x44, 32);
    reg16(0x40, 0x0306);
    reg16(0x42, 0x0105);
    reg16(0x44, 0x0002);
    reg16(0x46, 0x0002);
    reg16(0x48, 0x003F);
    reg16(0x4A, 0x1F);
    reg16(0x50, 0x00C2);
    reg16(0x54, 8);
    ppu_render();
    pixel("outside windows", 0, 0, 4);
    pixel("WIN1 hides BG1", 1, 0, 0);
    pixel("WIN0 priority", 3, 0, 2);
    pixel("WIN0 right edge", 6, 0, 4);
    pixel("WIN0 vertical edge", 3, 2, 4);
    reg16(0x40, 0xEC03);
    ppu_render();
    pixel("wrap left", 0, 0, 2);
    pixel("wrap right", 239, 0, 2);
    reg16(0, 0x0200);
    for (int fade = 0; fade <= 17; ++fade) {
        reg16(0x54, fade);
        ppu_render();
        pixel("dark ramp", 0, 0, 4 - 4 * (fade > 16 ? 16 : fade) / 16);
        reg16(0x50, 0x0082);
        ppu_render();
        u32 level = fade > 16 ? 16 : fade;
        u32 gb = 31 * level / 16;
        u32 expected = 0xFF000000u | (gb << 19) | (gb << 11) | ((4 + 27 * level / 16) << 3);
        if (ppu_get_framebuffer()[0] != expected) {
            fprintf(stderr, "bright ramp failed at %d\n", fade);
            failures++;
        }
        reg16(0x50, 0x00C2);
    }

    if (failures) {
        fprintf(stderr, "%d pixel checks failed\n", failures);
        return 1;
    }
    puts("Affine PPU pixel checks passed");
    return 0;
}
