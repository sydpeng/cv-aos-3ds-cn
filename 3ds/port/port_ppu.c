#include <string.h>
#include "types.h"
#include "aos_memory.h"
#include "gba/memory.h"
#include "gba/display.h"

/*
 * AoS 软件 PPU。
 * 读取 gRegBase（PPU 寄存器）、gVram、gPalram、gOam，渲染一帧到 RGBA8 帧缓冲。
 * 已实现：文字/仿射/位图三种背景 + 普通精灵。窗口/颜色混合/仿射精灵后续补。
 */

#define SCREEN_W 240
#define SCREEN_H 160

static u32 s_framebuffer[SCREEN_W * SCREEN_H];

/* GBA BGR555(16bit) → RGBA8888（内存字节序 [R,G,B,A]，供 C3D_SyncDisplayTransfer 的 RGBA8 输入） */
static inline u32 rgb555(u16 c) {
    u32 r = (c & 0x1F) << 3;
    u32 g = ((c >> 5) & 0x1F) << 3;
    u32 b = ((c >> 10) & 0x1F) << 3;
    return (0xFFu << 24) | (b << 16) | (g << 8) | r;
}

static inline u16 io16(u32 off) {
    return *(vu16 *)(gRegBase + off);
}

enum { OBJ_LAYER = 4, BACKDROP = 5 };
typedef struct { u16 color; u8 layer, semi; } Pixel;
static Pixel top[SCREEN_W * SCREEN_H], behind[SCREEN_W * SCREEN_H];
typedef struct { u16 color; u8 priority, semi; } ObjPixel;
static ObjPixel objects[SCREEN_W * SCREEN_H];
static u8 mask[SCREEN_W * SCREEN_H];

static void put(int pos, int layer, u16 color, int semi) {
    if (!(mask[pos] & (1 << layer))) return;
    behind[pos] = top[pos];
    top[pos] = (Pixel){color, layer, semi};
}

static int in_range(int coord, u16 range) {
    int start = range >> 8, end = range & 255;
    return start <= end ? coord >= start && coord < end : coord >= start || coord < end;
}

static int clamp16(int v) { return v > 16 ? 16 : v; }

static u16 mix555(u16 a, u16 b, int wa, int wb) {
    u16 result = 0;
    for (int shift = 0; shift <= 10; shift += 5) {
        int c = (((a >> shift) & 31) * wa + ((b >> shift) & 31) * wb) >> 4;
        result |= (c > 31 ? 31 : c) << shift;
    }
    return result;
}

/* HBlank DMA 逐扫描行滚动：标题/菜单用 DMA_START_HBLANK 写 BG 滚动寄存器，
 * 每扫描行的滚动值 = source[y % count]（波浪滚动）。 */
static const u16 *s_hblank_src;
static u16 *s_hblank_dst;
static u32 s_hblank_count;

void aos_hblank_dma_set(const void *src, void *dst, u32 count) {
    s_hblank_src = (const u16 *)src;
    s_hblank_dst = (u16 *)dst;
    s_hblank_count = count ? count : 0x10000;
}

/* 读某扫描行的滚动值：若该寄存器被 HBlank DMA 控制，取 source[y % count]，否则读寄存器 */
static s16 hblank_scroll(u32 reg_off, int y) {
    u16 *reg = (u16 *)(gRegBase + reg_off);
    if (s_hblank_src && s_hblank_dst == reg)
        return (s16)s_hblank_src[y % s_hblank_count];
    return (s16)io16(reg_off);
}

/* BGxX/Y 只有低 28 位有效：符号位为 bit27，低 8 位为小数。 */
static s32 affine_reference(u32 off) {
    u32 value = ((u32)io16(off + 2) << 16) | io16(off);
    value &= 0x0FFFFFFF;
    return (s32)(value & 0x07FFFFFF) - (s32)(value & 0x08000000);
}

/* 8 位色深（256 色）取 tile 像素 */
static inline u8 tile_px_8bpp(const u8 *tiles, u32 tile, int sx, int sy) {
    return tiles[tile * 64 + sy * 8 + sx];
}

/* 4 位色深（16 色）取 tile 像素 */
static inline u8 tile_px_4bpp(const u8 *tiles, u32 tile, int sx, int sy) {
    u8 b = tiles[tile * 32 + sy * 4 + (sx >> 1)];
    return (sx & 1) ? (b >> 4) : (b & 0xF);
}

static void render_text_bg(int bg) {
    u16 bgcnt = io16(0x008 + bg * 2);
    u32 charBase = (bgcnt >> 2) & 3;
    u32 screenBase = (bgcnt >> 8) & 0x1F;
    u32 is256 = (bgcnt >> 7) & 1;
    u32 size = (bgcnt >> 14) & 3;
    u32 width = (size & 1) ? 512 : 256;
    u32 height = (size & 2) ? 512 : 256;

    const u8 *map = gVram + screenBase * 0x800;
    const u8 *tiles = gVram + charBase * 0x4000;

    u32 tileW = width >> 3;         /* 瓦片列数（32 或 64） */
    u32 hBlocks = tileW >> 5;       /* 水平 screen block 数（1 或 2） */

    for (int y = 0; y < SCREEN_H; y++) {
        /* 每扫描行读滚动值：HBlank DMA 控制时取 source[y%count]（波浪滚动） */
        s32 hofs = hblank_scroll(0x010 + bg * 4, y);
        s32 vofs = hblank_scroll(0x012 + bg * 4, y);
        u32 mapY = (u32)(y + vofs) & (height - 1);
        u32 tileY = mapY >> 3;
        u32 py = mapY & 7;
        for (int x = 0; x < SCREEN_W; x++) {
            u32 mapX = (u32)(x + hofs) & (width - 1);
            u32 tileX = mapX >> 3;
            u32 px = mapX & 7;

            /* 大尺寸 BG 的瓦片表由多个 32x32 screen block 拼接：
             * 先水平块后垂直块，块内按 (offY*32+offX) 寻址 */
            u32 blkX = tileX >> 5;
            u32 blkY = tileY >> 5;
            u32 offX = tileX & 31;
            u32 offY = tileY & 31;
            u32 entryIdx = (blkY * hBlocks + blkX) * 1024 + offY * 32 + offX;
            u16 entry = *(const u16 *)(map + entryIdx * 2);
            u32 tile = entry & 0x3FF;
            u32 pal = (entry >> 12) & 0xF;
            int sx = (entry & (1 << 10)) ? (7 - (int)px) : (int)px;
            int sy = (entry & (1 << 11)) ? (7 - (int)py) : (int)py;

            u8 idx = is256 ? tile_px_8bpp(tiles, tile, sx, sy) : tile_px_4bpp(tiles, tile, sx, sy);
            if (idx == 0) continue;

            u32 palIdx = is256 ? idx : pal * 16 + idx;
            put(y * SCREEN_W + x, bg, ((const u16 *)gPalram)[palIdx], 0);
        }
    }
}

/* 仿射背景（Mode1 BG2 / Mode2 BG2,BG3）：8 位瓦片入口 + 旋转缩放变换 */
static void render_affine_bg(int bg) {
    u16 bgcnt = io16(0x008 + bg * 2);
    u32 charBase = (bgcnt >> 2) & 3;
    u32 screenBase = (bgcnt >> 8) & 0x1F;
    u32 size = (bgcnt >> 14) & 3;
    u32 mapW = 16u << size;
    u32 extent = mapW * 8;
    int wrap = (bgcnt & (1 << 13)) != 0;
    const u8 *map = gVram + screenBase * 0x800;
    const u8 *tiles = gVram + charBase * 0x4000;

    u32 rb = 0x020 + (bg - 2) * 0x10;
    s32 pa = (s16)io16(rb + 0x00);
    s32 pb = (s16)io16(rb + 0x02);
    s32 pc = (s16)io16(rb + 0x04);
    s32 pd = (s16)io16(rb + 0x06);
    s32 refX = affine_reference(rb + 0x08);
    s32 refY = affine_reference(rb + 0x0C);

    /* GBA 参数本身就是屏幕 → 地图变换，不能再次求逆。
     * 参考点对应屏幕左上角；逐像素累加保留 8 位小数。 */
    for (int y = 0; y < SCREEN_H; y++) {
        s32 sourceX = refX + pb * y;
        s32 sourceY = refY + pd * y;
        for (int x = 0; x < SCREEN_W; x++, sourceX += pa, sourceY += pc) {
            s32 mx = sourceX >> 8;
            s32 my = sourceY >> 8;
            if (wrap) {
                mx = (u32)mx & (extent - 1);
                my = (u32)my & (extent - 1);
            } else if (mx < 0 || mx >= (s32)extent || my < 0 || my >= (s32)extent) {
                continue;
            }
            u32 tileX = (u32)mx >> 3;
            u32 tileY = (u32)my >> 3;
            u32 px = (u32)mx & 7;
            u32 py = (u32)my & 7;
            u8 tile = map[tileY * mapW + tileX]; /* 8 位入口 */
            u8 idx = tile_px_8bpp(tiles, tile, (int)px, (int)py); /* 仿射 BG 是 8bpp */
            if (idx == 0) continue;
            put(y * SCREEN_W + x, bg, ((const u16 *)gPalram)[idx], 0);
        }
    }
}

/* 位图背景（Mode 3/4/5）：BG2 是位图帧缓冲 */
static void render_bitmap_bg(int mode) {
    if (mode == 4) {
        /* 8 位调色板索引位图（240x160） */
        const u8 *fb = (const u8 *)gVram;
        for (int y = 0; y < SCREEN_H; y++) {
            for (int x = 0; x < SCREEN_W; x++) {
                u8 idx = fb[y * 240 + x];
                if (idx == 0) continue;
                put(y * SCREEN_W + x, 2, ((const u16 *)gPalram)[idx], 0);
            }
        }
    } else {
        /* 16 位 RGB555 位图（Mode3: 240x160, Mode5: 160x128） */
        const u16 *fb = (const u16 *)gVram;
        int w = (mode == 5) ? 160 : 240;
        int h = (mode == 5) ? 128 : 160;
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                put(y * SCREEN_W + x, 2, fb[y * w + x], 0);
            }
        }
    }
}

/* Render regular and affine objects through the same tile and window pipeline. */
static void render_sprites(void) {
    u16 dispcnt = io16(0x000);
    int obj_1d = (dispcnt & DCNT_OBJ_1D) != 0;

    /* 从后往前绘制（OAM 顺序决定同优先级时的覆盖） */
    for (int i = 127; i >= 0; i--) {
        const u16 *oam = (const u16 *)gOam + i * 4;
        u16 a0 = oam[0], a1 = oam[1], a2 = oam[2];
        int y = a0 & 0xFF;
        int x = a1 & 0x1FF;
        u32 mode = (a0 >> 10) & 3;
        if (mode == 3 || (mode == 2 && !(dispcnt & DCNT_WINOBJ))) continue;               /* 禁用 */
        int affine = (a0 >> 8) & 1;
        int doubleSize = (a0 >> 9) & 1;
        if (!affine && doubleSize) continue;
        u32 shape = (a0 >> 14) & 3;
        u32 is256 = (a0 >> 13) & 1;
        u32 hflip = (a1 >> 12) & 1;
        u32 vflip = (a1 >> 13) & 1;
        u32 sizeBits = (a1 >> 14) & 3;
        u32 tile = a2 & 0x3FF;
        u32 pal = (a2 >> 12) & 0xF;

        /* 尺寸表 */
        static const u8 widths[4][4] = {
            { 8, 16, 32, 64 },   /* 方形 */
            { 16, 32, 32, 64 },  /* 横向 */
            { 8, 8, 16, 32 },    /* 纵向 */
            { 0, 0, 0, 0 },
        };
        static const u8 heights[4][4] = {
            { 8, 16, 32, 64 },
            { 8, 8, 16, 32 },
            { 16, 32, 32, 64 },
            { 0, 0, 0, 0 },
        };
        int w = widths[shape][sizeBits];
        int h = heights[shape][sizeBits];
        if (w == 0) continue;

        /* 屏幕坐标（GBA 用 512x256 虚拟坐标，超出则包裹） */
        if (x >= 256) x -= 512;
        if (y >= SCREEN_H) y -= 256;

        int bw = affine && doubleSize ? 2 * w : w;
        int bh = affine && doubleSize ? 2 * h : h;
        const s16 *matrix = (const s16 *)gOam + ((a1 >> 9) & 31) * 16;
        for (int oy = 0; oy < bh; oy++) {
            int sy = y + oy;
            if (sy < 0 || sy >= SCREEN_H) continue;
            for (int ox = 0; ox < bw; ox++) {
                int sx = x + ox;
                if (sx < 0 || sx >= SCREEN_W) continue;

                int tx = hflip ? (w - 1 - ox) : ox;
                int ty = vflip ? (h - 1 - oy) : oy;
                if (affine) {
                    int dx = ox - bw / 2, dy = oy - bh / 2;
                    tx = ((matrix[3] * dx + matrix[7] * dy) >> 8) + w / 2;
                    ty = ((matrix[11] * dx + matrix[15] * dy) >> 8) + h / 2;
                    if (tx < 0 || tx >= w || ty < 0 || ty >= h) continue;
                }
                /* OBJ 索引以 32 字节为单位，2D 模式每行跨 32 单位。 */
                u32 units = is256 ? 2 : 1;
                u32 stride = obj_1d ? (w >> 3) * units : 32;
                u32 base = (!obj_1d && is256) ? (tile & ~1u) : tile;
                u32 unit = base + (ty >> 3) * stride + (tx >> 3) * units;
                u32 byte = unit * 32 + (ty & 7) * (is256 ? 8 : 4)
                         + (is256 ? (tx & 7) : ((tx & 7) >> 1));
                u8 data = gVram[0x10000 + (byte & 0x7FFF)];
                u8 cidx = is256 ? data : ((data >> ((tx & 1) * 4)) & 15);
                if (cidx == 0) continue;
                u32 palIdx = is256 ? cidx : pal * 16 + cidx;
                int pos = sy * SCREEN_W + sx;
                if (mode == 2) {
                    mask[pos] = io16(0x04A) >> 8;
                } else if (((a2 >> 10) & 3) <= objects[pos].priority) {
                    objects[pos] = (ObjPixel){((const u16 *)gPalram)[0x100 + palIdx],
                                              (a2 >> 10) & 3, mode == 1};
                }
            }
        }
    }
}

void ppu_render(void) {
    u16 dispcnt = io16(0x000);
    u32 mode = dispcnt & 7;

    u16 backdrop = ((const u16 *)gPalram)[0];
    if (dispcnt & DCNT_BLANK) {
        for (int i = 0; i < SCREEN_W * SCREEN_H; i++) s_framebuffer[i] = rgb555(0x7FFF);
        return;
    }
    memset(mask, (dispcnt & 0xE000) ? io16(0x04A) & 63 : 63, sizeof(mask));
    memset(objects, 0xFF, sizeof(objects));
    if (dispcnt & DCNT_OBJ) render_sprites();
    /* WIN0 优先于 WIN1，两者均优先于 OBJ 窗口。 */
    for (int win = 1; win >= 0; win--) {
        if (!(dispcnt & (1 << (13 + win)))) continue;
        u16 horizontal = io16(0x040 + win * 2), vertical = io16(0x044 + win * 2);
        u8 enable = io16(0x048) >> (win * 8);
        for (int y = 0; y < SCREEN_H; y++) {
            if (!in_range(y, vertical)) continue;
            for (int x = 0; x < SCREEN_W; x++)
                if (in_range(x, horizontal)) mask[y * SCREEN_W + x] = enable;
        }
    }
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
        behind[i] = top[i] = (Pixel){backdrop, BACKDROP, 0};
    for (int priority = 3; priority >= 0; priority--) {
        for (int bg = 3; bg >= 0; bg--) {
            if (!(dispcnt & (DCNT_BG0 << bg)) || (io16(8 + bg * 2) & 3) != priority) continue;
            if (mode == 0 || (mode == 1 && bg < 2)) render_text_bg(bg);
            else if ((mode == 1 && bg == 2) || (mode == 2 && bg >= 2)) render_affine_bg(bg);
            else if (mode >= 3 && mode <= 5 && bg == 2) render_bitmap_bg(mode);
        }
        if (dispcnt & DCNT_OBJ) {
            for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
                if (objects[i].priority == priority)
                    put(i, OBJ_LAYER, objects[i].color, objects[i].semi);
        }
    }
    u16 control = io16(0x050), alpha = io16(0x052);
    int eva = clamp16(alpha & 31), evb = clamp16((alpha >> 8) & 31);
    int fade = clamp16(io16(0x054) & 31), effect = (control >> 6) & 3;
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) {
        Pixel front = top[i], back = behind[i];
        u16 color = front.color;
        if (mask[i] & 32) {
            int first = control & (1 << front.layer);
            int second = control & (256 << back.layer);
            if ((front.semi || (effect == 1 && first)) && second && front.layer != BACKDROP)
                color = mix555(color, back.color, eva, evb);
            else if (first && effect == 2)
                color += mix555(0x7FFF - color, 0, fade, 0);
            else if (first && effect == 3)
                color -= mix555(color, 0, fade, 0);
        }
        s_framebuffer[i] = rgb555(color);
    }
}

u32 *ppu_get_framebuffer(void) {
    return s_framebuffer;
}
