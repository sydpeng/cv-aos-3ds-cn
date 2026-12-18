#include "aos_memory.h"
#include "stereo.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

_Alignas(4) u8 gRegBase[AOS_REG_SIZE], gVram[AOS_VRAM_SIZE];
_Alignas(4) u8 gPalram[AOS_PALRAM_SIZE], gOam[AOS_OAM_SIZE];
void stereo_test_layers(int mid, int far);
void stereo_test_title(int q);
void stereo_test_eighths(int value);
void ppu_render(void);
u32 *ppu_get_framebuffer(void);

static void reg(unsigned off, u16 v) { memcpy(gRegBase + off, &v, 2); }

static void test_title(void)
{
    extern int ppu_force_composite;
    assert(stereo_title_visible(GAME_MODE_TITLE_SCREEN, 2, 0x9401));
    assert(stereo_title_visible(GAME_MODE_TITLE_SCREEN, 9, 0x9701));
    assert(!stereo_title_visible(GAME_MODE_TITLE_SCREEN, 0, 0x9401));
    assert(!stereo_title_visible(GAME_MODE_TITLE_SCREEN, 8, 0x9481));
    assert(!stereo_title_visible(GAME_MODE_TITLE_SCREEN, 8, 0x9400));
    assert(!stereo_title_visible(GAME_MODE_MAIN_MENU, 8, 0x9401));
    memset(gRegBase, 0, sizeof(gRegBase));
    memset(gVram, 0, sizeof(gVram));
    memset(gPalram, 0, sizeof(gPalram));
    reg(0, 0x0401);
    reg(12, 0x5E82);
    for (int i = 0; i < 64; ++i) gVram[i] = 1 + (i % 8 + i / 8) % 8;
    for (int i = 1; i <= 8; ++i) gPalram[i * 2] = i;
    reg(0x28, 16 << 8);
    reg(0x2C, 16 << 8);
    static u32 flat[240 * 160];
    for (int rotate = 0; rotate <= 1; ++rotate) {
        reg(0x20, rotate ? 0 : 256);
        reg(0x24, rotate ? 256 : 0);
        for (int path = 0; path < 2; ++path) {
            ppu_force_composite = path;
            stereo_test_title(0);
            ppu_render();
            assert(!stereo_right_buffer());
            memcpy(flat, ppu_get_framebuffer(), sizeof(flat));
            stereo_test_title(32);
            ppu_render();
            assert(stereo_active_eighths() == 32);
            for (int x = 2; x < 236; ++x) {
                assert(ppu_get_framebuffer()[x] == flat[x + 2]);
                assert(stereo_right_buffer()[x] == flat[x - 2]);
            }
            assert(ppu_get_framebuffer()[8] != stereo_right_buffer()[8]);
        }
    }
    ppu_force_composite = 0;
    reg(0, 0x0501);
    reg(8, 0x1C84);
    memset(gVram + 0x4000, 6, 64);
    ppu_render();
    assert(!memcmp(ppu_get_framebuffer(), stereo_right_buffer(), sizeof(flat)));
    stereo_test_title(0);
    ppu_render();
    assert(!stereo_right_buffer() && !stereo_active_eighths());
}

int main(void)
{
    assert(stereo_perf_slider(0) == 0 && stereo_perf_slider(1) == 1);
    assert(stereo_perf_slider(.56f) == .56f);
    assert(stereo_eighths(.3689f, 0) == 8);
    for (int n = 300; n < 560; ++n) {
        float input = stereo_perf_slider(n / 1000.f);
        assert(stereo_level(input, 0) == 2 && stereo_eighths(input, 0) == 10);
    }
    int level = 0;
    for (int i = 0; i < 60; ++i) {
        level = stereo_level((i % 9) * .01f, level);
        assert(level == 0);
    }
    assert(stereo_level(.09f, 0) == 1);
    assert(stereo_level(.07f, 1) == 1);
    assert(stereo_level(.04f, 1) == 0);
    assert(stereo_level(.5f, 0) == 2 && stereo_level(.5f, 4) == 2);
    assert(stereo_level(1, 0) == 4 && stereo_level(0, 4) == 0);
    const float edge[] = {0, .28f, .54f, .88f};
    for (int i = 1; i <= 3; ++i) {
        assert(stereo_level(edge[i], i) == i);
        assert(stereo_level(edge[i], i + 1) == i + 1);
        assert(stereo_level(edge[i] + .03f, i) == i + 1);
        assert(stereo_level(edge[i] - .03f, i + 1) == i);
    }
    assert(!stereo_depth(0, GAME_MODE_IN_GAME, 1, 0, 0, 0x1F00));
    assert(stereo_depth(2, GAME_MODE_IN_GAME, 1, 0, 0, 0x1F00) == 2);
    assert(stereo_depth(4, GAME_MODE_IN_GAME, 1, 0, 0, 0x1F00) == 4);
    assert(!stereo_depth(4, GAME_MODE_IN_GAME, 1, 0, STATE_EVENT_RUNNING, 0x1F00));
    assert(!stereo_depth(4, GAME_MODE_IN_GAME, 1, 1, 0, 0x1F00));
    assert(!stereo_depth(4, GAME_MODE_MAIN_MENU, 1, 0, 0, 0x1F00));
    for (int sub = 0; sub < 16; ++sub)
        if (sub != 1) assert(!stereo_depth(4, GAME_MODE_IN_GAME, sub, 0, 0, 0x1F00));

    assert(stereo_event_flags(STATE_EVENT_RUNNING | STATE_DOOR_ACTIVE, 0) == 0);
    assert(stereo_event_flags(STATE_EVENT_RUNNING, 1) == 0);
    assert(stereo_event_flags(STATE_EVENT_RUNNING, 0) == STATE_EVENT_RUNNING);
    assert(stereo_event_flags(STATE_WARP_ACTIVE | STATE_EVENT_RUNNING, 1) == STATE_WARP_ACTIVE);
    int last = 0;
    for (int i = 9; i <= 100; ++i) {
        int q = stereo_eighths(i / 100.f, last);
        assert(q >= last && (i == 9 || q <= last + 1));
        last = q;
    }
    assert(last == 32 && stereo_eighths(.5f, 0) == 12 && !stereo_eighths(0, last));
    static u32 reference[240 * 160];
    for (int i = 0; i < 256; ++i) gPalram[i * 2] = i;
    for (int i = 0; i < 64; ++i) gVram[i] = (i % 8) + 1;
    for (int bg = 0; bg < 4; ++bg) {
        reg(0, 1 << (8 + bg));
        reg(8 + bg * 2, 0x0880);
        for (int scroll = 0; scroll < 9; ++scroll) {
            reg(16 + bg * 4, scroll);
            stereo_test_layers(0, 0);
            ppu_render();
            assert(!stereo_right_buffer());
            memcpy(reference, ppu_get_framebuffer(), sizeof(reference));
            for (int depth = 1; depth <= 4; ++depth) {
                stereo_test_layers(depth / 2, depth);
                ppu_render();
                int d = bg == 3 ? depth : bg == 2 ? depth / 2 : 0;
                for (int x = 0; x < 240; ++x) {
                    int l = x + (d + 1) / 2, r = x - d / 2;
                    assert(ppu_get_framebuffer()[x] == reference[l > 239 ? 239 : l]);
                    assert(stereo_right_buffer()[x] == reference[r < 0 ? 0 : r]);
                }
            }
        }
    }
    reg(0, 0x0800);
    reg(0x0E, 0x0883);
    reg(0x1C, 0);
    for (int q = 1; q <= 32; ++q) {
        int nearest = stereo_far_pixels(q);
        assert(nearest >= 1 && nearest <= 4);
        stereo_test_layers(0, nearest);
        stereo_test_eighths(q);
        ppu_render();
        assert(stereo_active_eighths() == q);
        for (int eye = 0; eye < 2; ++eye) {
            const u32 *pixels = eye ? stereo_right_buffer() : ppu_get_framebuffer();
            int shift = (q / 8 + !eye) / 2;
            int f = ((q / 8) % 2 == eye) ? q % 8 : 0;
            for (int x = 0; x < 240; ++x) {
                int i = x + (eye ? -shift : shift);
                int j = i + (eye ? -1 : 1);
                i = i < 0 ? 0 : i > 239 ? 239 : i;
                j = j < 0 ? 0 : j > 239 ? 239 : j;
                assert((pixels[x] & 255) == (unsigned)((i % 8 + 1) * (8 - f) + (j % 8 + 1) * f));
            }
        }
    }
    /* 远景与精灵的遮挡边缘必须由每只眼睛独立合成。 */
    reg(0, 0x1800);
    for (int i = 1; i < 128; ++i) gOam[8*i+1] = 2;
    gOam[2] = 32;
    gPalram[514] = 15;
    memset(gVram + 0x10000, 0x11, 32);
    ppu_render();
    for (int x = 32; x < 40; ++x)
        assert(ppu_get_framebuffer()[x] == stereo_right_buffer()[x] &&
               stereo_right_buffer()[x] == 0xFF000078u);
    assert(ppu_get_framebuffer()[40] != stereo_right_buffer()[40]);
    /* 移动精灵经过远景时，逐档淡出仍应与单眼的同一屏幕位置一致。 */
    reg(0x50, 0x00FF);
    for (int fade = 0; fade <= 16; ++fade) {
        int x = 12 + fade * 13;
        gOam[2] = x;
        reg(0x54, fade);
        stereo_test_layers(0, 0);
        ppu_render();
        memcpy(reference, ppu_get_framebuffer(), sizeof(reference));
        stereo_test_layers(0, 4);
        ppu_render();
        for (int y = 0; y < 8; ++y) {
            int start = y * 240 + x;
            assert(!memcmp(reference + start, ppu_get_framebuffer() + start, 8 * sizeof(u32)));
            assert(!memcmp(reference + start, stereo_right_buffer() + start, 8 * sizeof(u32)));
        }
        if (fade == 16) {
            assert(!memcmp(reference, ppu_get_framebuffer(), sizeof(reference)));
            assert(!memcmp(reference, stereo_right_buffer(), sizeof(reference)));
        }
    }
    reg(0x54, 0);
    gOam[2] = 32;
    /* 将共享图层的双眼输出与逐眼通用合成对照，覆盖水面和窗口。 */
    extern int ppu_force_composite;
    static u32 expected_right[240 * 160];
    reg(14, 0x0803);
    reg(12, 0x0900);
    reg(0x1C, 0);
    reg(0x40, 0x01EF);
    reg(0x44, 0x009F);
    reg(0x48, 0x37);
    reg(0x4A, 0x3F);
    reg(0x52, 0x0808);
    gVram[0x4800] = 1;
    for (int i = 0; i < 64; ++i) gVram[i] = (i * 13) & 0x77;
    for (int i = 0; i < 32; ++i) {
        reg(0, i & 1 ? 0x3C00 : 0x1C00);
        reg(0x50, i & 2 ? 0x1A44 : 0x1F40);
        reg(0x1C, i & 4 ? 1 : 0);
        stereo_test_layers(i & 2 ? 0 : 1, 1 + i / 8);
        ppu_force_composite = 1;
        ppu_render();
        memcpy(reference, ppu_get_framebuffer(), sizeof(reference));
        memcpy(expected_right, stereo_right_buffer(), sizeof(expected_right));
        ppu_force_composite = 0;
        ppu_render();
        assert(!memcmp(reference, ppu_get_framebuffer(), sizeof(reference)));
        assert(!memcmp(expected_right, stereo_right_buffer(), sizeof(expected_right)));
    }
    stereo_test_layers(0, 0);
    ppu_render();
    assert(!stereo_right_buffer());
    test_title();
    puts("Stereo depth, plane, edge and sprite checks passed");
}
