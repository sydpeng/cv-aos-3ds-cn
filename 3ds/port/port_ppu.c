#include "types.h"
#include "aos_memory.h"
#include "gba/memory.h"
#include "gba/display.h"

/*
 * AoS 软件 PPU（聚焦实现）。
 * 读取 gRegBase（PPU 寄存器）、gVram、gPalram、gOam，渲染一帧到 RGBA8 帧缓冲。
 * 当前支持：文字背景（Mode 0/1）、普通精灵（非仿射）。仿射/窗口/混合后续补。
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
    u16 dispcnt = io16(0x000);
    u32 charBase = (bgcnt >> 2) & 3;
    u32 screenBase = (bgcnt >> 8) & 0x1F;
    u32 is256 = (bgcnt >> 7) & 1;
    u32 size = (bgcnt >> 14) & 3;
    u32 width = (size & 1) ? 512 : 256;
    u32 height = (size & 2) ? 512 : 256;
    s32 hofs = (s16)io16(0x010 + bg * 4);
    s32 vofs = (s16)io16(0x012 + bg * 4);

    const u8 *map = gVram + screenBase * 0x800;
    const u8 *tiles = gVram + charBase * 0x4000;

    u32 tileW = width >> 3;         /* 瓦片列数（32 或 64） */
    u32 hBlocks = tileW >> 5;       /* 水平 screen block 数（1 或 2） */

    for (int y = 0; y < SCREEN_H; y++) {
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
            s_framebuffer[y * SCREEN_W + x] = rgb555(((const u16 *)gPalram)[palIdx]);
        }
    }
}

/* 仿射背景（Mode1 BG2 / Mode2 BG2,BG3）：8 位瓦片入口 + 旋转缩放变换 */
static void render_affine_bg(int bg) {
    u16 bgcnt = io16(0x008 + bg * 2);
    u32 charBase = (bgcnt >> 2) & 3;
    u32 screenBase = (bgcnt >> 8) & 0x1F;
    u32 size = (bgcnt >> 14) & 3;
    static const u32 map_sizes[4][2] = { {16,16}, {32,32}, {32,16}, {16,32} };
    u32 mapW = map_sizes[size][0];
    u32 mapH = map_sizes[size][1];
    const u8 *map = gVram + screenBase * 0x800;
    const u8 *tiles = gVram + charBase * 0x4000;

    u32 rb = 0x020 + (bg - 2) * 0x10;
    s32 pa = (s16)io16(rb + 0x00);
    s32 pb = (s16)io16(rb + 0x02);
    s32 pc = (s16)io16(rb + 0x04);
    s32 pd = (s16)io16(rb + 0x06);
    s32 refX = (s32)((io16(rb + 0x0A) << 16) | io16(rb + 0x08)); /* 24.8 定点 */
    s32 refY = (s32)((io16(rb + 0x0E) << 16) | io16(rb + 0x0C));
    s32 refXpx = refX >> 8;
    s32 refYpx = refY >> 8;

    s32 det = pa * pd - pb * pc;
    if (det == 0) return;

    /* 逆映射（屏幕像素 → 地图像素），无空洞。
     * 公式：sx = A(mx-x0)+B(my-y0)+x0 → 逆变换 mx=(D*dx-B*dy)/det + x0 */
    for (int y = 0; y < SCREEN_H; y++) {
        s32 dy = (y << 8) - refY;
        for (int x = 0; x < SCREEN_W; x++) {
            s32 dx = (x << 8) - refX;
            s32 mx = (dx * pd - dy * pb) / det + refXpx;
            s32 my = (dy * pa - dx * pc) / det + refYpx;
            if (mx < 0 || mx >= (s32)(mapW * 8) || my < 0 || my >= (s32)(mapH * 8)) continue;
            u32 tileX = (u32)mx >> 3;
            u32 tileY = (u32)my >> 3;
            u32 px = (u32)mx & 7;
            u32 py = (u32)my & 7;
            u8 tile = map[tileY * mapW + tileX]; /* 8 位入口 */
            u8 idx = tile_px_8bpp(tiles, tile, (int)px, (int)py); /* 仿射 BG 是 8bpp */
            if (idx == 0) continue;
            s_framebuffer[y * SCREEN_W + x] = rgb555(((const u16 *)gPalram)[idx]);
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
                s_framebuffer[y * SCREEN_W + x] = rgb555(((const u16 *)gPalram)[idx]);
            }
        }
    } else {
        /* 16 位 RGB555 位图（Mode3: 240x160, Mode5: 160x128） */
        const u16 *fb = (const u16 *)gVram;
        int w = (mode == 5) ? 160 : 240;
        int h = (mode == 5) ? 128 : 160;
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                s_framebuffer[y * SCREEN_W + x] = rgb555(fb[y * w + x]);
            }
        }
    }
}

/* 普通精灵（非仿射） */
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
        if (mode == 3) continue;               /* 禁用 */
        if ((a0 >> 9) & 1) continue;           /* 仿射，暂不支持 */
        u32 shape = (a0 >> 14) & 3;
        u32 is256 = (a0 >> 12) & 1;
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
        if (y >= 256) y -= 256;

        for (int oy = 0; oy < h; oy++) {
            int sy = y + oy;
            if (sy < 0 || sy >= SCREEN_H) continue;
            for (int ox = 0; ox < w; ox++) {
                int sx = x + ox;
                if (sx < 0 || sx >= SCREEN_W) continue;

                int tx = hflip ? (w - 1 - ox) : ox;
                int ty = vflip ? (h - 1 - oy) : oy;
                u32 localTile;
                int px, py;
                if (obj_1d) {
                    u32 tileRow = (ty >> 3) * (w >> 3);
                    u32 tileCol = (tx >> 3);
                    localTile = tile + tileRow + tileCol;
                    px = tx & 7;
                    py = ty & 7;
                } else {
                    /* 2D 映射：tile 索引在 32x32 网格 */
                    u32 base = tile & 0x3E0;
                    u32 idx = (tile & 0x1F) + (tx >> 3);
                    u32 idy = (ty >> 3) + (tile >> 5);
                    localTile = base + (idy * 32) + idx;
                    px = tx & 7;
                    py = ty & 7;
                }

                u8 cidx = is256 ? tile_px_8bpp(gVram, localTile, px, py)
                                : tile_px_4bpp(gVram, localTile, px, py);
                if (cidx == 0) continue;
                u32 palIdx = is256 ? cidx : pal * 16 + cidx;
                s_framebuffer[sy * SCREEN_W + sx] = rgb555(((const u16 *)gPalram)[0x100 + palIdx]);
            }
        }
    }
}

void ppu_render(void) {
    u16 dispcnt = io16(0x000);
    u32 mode = dispcnt & 7;

    /* 背景色 = BG 调色板[0] */
    u32 backdrop = rgb555(((const u16 *)gPalram)[0]);
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) s_framebuffer[i] = backdrop;

    if (dispcnt & DCNT_BLANK) return;

    if (mode >= 3) {
        /* 位图模式：只有 BG2 位图 */
        render_bitmap_bg(mode);
    } else {
        /* 按优先级从低到高绘制背景（3 最底，0 最顶）；同优先级时 BG 编号小的在上 */
        for (int prio = 3; prio >= 0; prio--) {
            for (int bg = 3; bg >= 0; bg--) {
                if (!(dispcnt & (DCNT_BG0 << bg))) continue;
                u16 bgcnt = io16(0x008 + bg * 2);
                if ((bgcnt & 3) != (u32)prio) continue;
                int is_affine = (mode == 1 && bg == 2) || (mode == 2 && (bg == 2 || bg == 3));
                if (is_affine)
                    render_affine_bg(bg);
                else
                    render_text_bg(bg);
            }
        }
    }

    if (dispcnt & DCNT_OBJ) render_sprites();
}

u32 *ppu_get_framebuffer(void) {
    return s_framebuffer;
}
