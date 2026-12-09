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
static u32 s_bg_fb[SCREEN_W * SCREEN_H];   /* 仅背景（backdrop+BG，不含 OBJ），供 alpha 混合第二目标 */
static u8  s_layer[SCREEN_W * SCREEN_H];   /* 每像素顶层：0=背景,1=BG0,2=BG1,3=BG2,4=BG3,5=OBJ */
static u8  s_win_enable[SCREEN_W * SCREEN_H]; /* 每像素窗口启用掩码 bit0-4=BG0-3,OBJ */
static u32 *s_fb = s_framebuffer;          /* 当前渲染目标（主渲染=s_framebuffer，快照=s_bg_fb） */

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
            if (!(s_win_enable[y * SCREEN_W + x] & (1 << bg))) continue; /* 窗口屏蔽 */
            s_fb[y * SCREEN_W + x] = rgb555(((const u16 *)gPalram)[palIdx]);
            s_layer[y * SCREEN_W + x] = (u8)(bg + 1);
        }
    }
}

/* 仿射背景（Mode1 BG2 / Mode2 BG2,BG3）：8 位瓦片入口 + 旋转缩放变换。
 * 公式（Tonc affbg）：p = dx + P·q，P 是「屏幕→纹理」变换。
 * 即对屏幕像素 q，纹理坐标 p = (P·q) + dx（8.8 定点 P，24.8 定点 dx）。 */
static void render_affine_bg(int bg) {
    u16 bgcnt = io16(0x008 + bg * 2);
    u32 charBase = (bgcnt >> 2) & 3;
    u32 screenBase = (bgcnt >> 8) & 0x1F;
    u32 size = (bgcnt >> 14) & 3;
    /* 仿射 BG 尺寸是正方形瓦片：16/32/64/128（与文字 BG 不同！） */
    static const u32 map_sizes[4] = { 16, 32, 64, 128 };
    u32 mapW = map_sizes[size];
    u32 mapH = map_sizes[size];
    const u8 *map = gVram + screenBase * 0x800;
    const u8 *tiles = gVram + charBase * 0x4000;

    u32 rb = 0x020 + (bg - 2) * 0x10;
    s32 pa = (s16)io16(rb + 0x00);
    s32 pb = (s16)io16(rb + 0x02);
    s32 pc = (s16)io16(rb + 0x04);
    s32 pd = (s16)io16(rb + 0x06);
    s32 dx = (s32)((io16(rb + 0x0A) << 16) | io16(rb + 0x08)); /* 24.8 定点 */
    s32 dy = (s32)((io16(rb + 0x0E) << 16) | io16(rb + 0x0C));
    s32 dxpx = dx >> 8;
    s32 dypx = dy >> 8;
    int wrap = (bgcnt & (1 << 13)) != 0; /* BG_WRAP：是否环绕 */
    s32 mapWpx = (s32)(mapW * 8);
    s32 mapHpx = (s32)(mapH * 8);

    /* 屏幕 → 纹理：p = P·q + dx */
    for (int y = 0; y < SCREEN_H; y++) {
        for (int x = 0; x < SCREEN_W; x++) {
            s32 texX = (pa * x + pb * y) / 256 + dxpx;
            s32 texY = (pc * x + pd * y) / 256 + dypx;
            if (texX < 0 || texX >= mapWpx || texY < 0 || texY >= mapHpx) {
                if (!wrap) continue; /* 外部透明 */
                texX &= mapWpx - 1;
                texY &= mapHpx - 1;
            }
            u32 tileX = (u32)texX >> 3;
            u32 tileY = (u32)texY >> 3;
            u32 px = (u32)texX & 7;
            u32 py = (u32)texY & 7;
            u8 tile = map[tileY * mapW + tileX]; /* 8 位入口，线性布局 */
            u8 idx = tile_px_8bpp(tiles, tile, (int)px, (int)py); /* 仿射 BG 是 8bpp */
            if (idx == 0) continue;
            if (!(s_win_enable[y * SCREEN_W + x] & (1 << bg))) continue; /* 窗口屏蔽 */
            s_fb[y * SCREEN_W + x] = rgb555(((const u16 *)gPalram)[idx]);
            s_layer[y * SCREEN_W + x] = (u8)(bg + 1);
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
                if (!(s_win_enable[y * SCREEN_W + x] & (1 << 2))) continue; /* 窗口屏蔽 */
                s_fb[y * SCREEN_W + x] = rgb555(((const u16 *)gPalram)[idx]);
                s_layer[y * SCREEN_W + x] = 3; /* BG2 */
            }
        }
    } else {
        /* 16 位 RGB555 位图（Mode3: 240x160, Mode5: 160x128） */
        const u16 *fb = (const u16 *)gVram;
        int w = (mode == 5) ? 160 : 240;
        int h = (mode == 5) ? 128 : 160;
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                if (!(s_win_enable[y * SCREEN_W + x] & (1 << 2))) continue; /* 窗口屏蔽 */
                s_fb[y * SCREEN_W + x] = rgb555(fb[y * w + x]);
                s_layer[y * SCREEN_W + x] = 3; /* BG2 */
            }
        }
    }
}

/* 精灵瓦片像素（1D/2D 映射） */
static inline u8 obj_tile_px(u32 tile, int tx, int ty, int w, u32 is256, int obj_1d) {
    u32 localTile;
    int px, py;
    if (obj_1d) {
        localTile = tile + (ty >> 3) * (w >> 3) + (tx >> 3);
        px = tx & 7; py = ty & 7;
    } else {
        u32 base = tile & 0x3E0;
        u32 idx = (tile & 0x1F) + (tx >> 3);
        u32 idy = (ty >> 3) + (tile >> 5);
        localTile = base + (idy * 32) + idx;
        px = tx & 7; py = ty & 7;
    }
    return is256 ? tile_px_8bpp(gVram, localTile, px, py)
                 : tile_px_4bpp(gVram, localTile, px, py);
}

/* 精灵（普通 + 仿射），只画指定优先级的 */
static void render_sprites(int prio) {
    u16 dispcnt = io16(0x000);
    int obj_1d = (dispcnt & DCNT_OBJ_1D) != 0;

    static const u8 widths[3][4] = {
        { 8, 16, 32, 64 },   /* 方形 */
        { 16, 32, 32, 64 },  /* 横向 */
        { 8, 8, 16, 32 },    /* 纵向 */
    };
    static const u8 heights[3][4] = {
        { 8, 16, 32, 64 },
        { 8, 8, 16, 32 },
        { 16, 32, 32, 64 },
    };

    /* 从后往前绘制（索引小的在上） */
    for (int i = 127; i >= 0; i--) {
        const u16 *oam = (const u16 *)gOam + i * 4;
        u16 a0 = oam[0], a1 = oam[1], a2 = oam[2];
        int y = a0 & 0xFF;
        int x = a1 & 0x1FF;
        u32 affine = (a0 >> 8) & 1;   /* bit8 */
        u32 dbl    = (a0 >> 9) & 1;   /* bit9 双倍 */
        u32 blend  = (a0 >> 10) & 3;  /* bit10-11 混合模式 */
        if (blend == 3) continue;     /* 禁止 */
        u32 shape  = (a0 >> 14) & 3;
        u32 is256  = (a0 >> 13) & 1;  /* bit13 8bpp */
        if (shape >= 3) continue;
        u32 hflip = (a1 >> 12) & 1;
        u32 vflip = (a1 >> 13) & 1;
        u32 sizeBits = (a1 >> 14) & 3;
        u32 tile = a2 & 0x3FF;
        u32 pal  = (a2 >> 12) & 0xF;
        u32 oamPri = (a2 >> 10) & 3;  /* OBJ 优先级（0 最高） */
        if (oamPri != (u32)prio) continue;

        int w = widths[shape][sizeBits];
        int h = heights[shape][sizeBits];

        if (x >= 256) x -= 512;
        if (y >= 256) y -= 256;

        if (affine) {
            /* 仿射精灵：p = p0 + P·(q-q0)，以精灵中心为原点 */
            u32 affId = (a1 >> 9) & 0x1F;
            const u16 *aff = (const u16 *)gOam + affId * 16; /* 32 字节/矩阵 */
            s32 pa = (s16)aff[3];
            s32 pb = (s16)aff[7];
            s32 pc = (s16)aff[11];
            s32 pd = (s16)aff[15];

            int bw = dbl ? w * 2 : w;
            int bh = dbl ? h * 2 : h;
            int hw = bw >> 1;  /* 中心偏移（dbl 时=w，否则=w/2） */
            int hh = bh >> 1;

            for (int oy = 0; oy < bh; oy++) {
                int sy = y + oy;
                if (sy < 0 || sy >= SCREEN_H) continue;
                int iy = oy - hh;
                for (int ox = 0; ox < bw; ox++) {
                    int sx = x + ox;
                    if (sx < 0 || sx >= SCREEN_W) continue;
                    int ix = ox - hw;
                    int tx = (pa * ix + pb * iy) / 256 + (w >> 1);
                    int ty = (pc * ix + pd * iy) / 256 + (h >> 1);
                    if (tx < 0 || tx >= w || ty < 0 || ty >= h) continue; /* 裁剪 */
                    u8 cidx = obj_tile_px(tile, tx, ty, w, is256, obj_1d);
                    if (cidx == 0) continue;
                    u32 palIdx = is256 ? cidx : pal * 16 + cidx;
                    if (!(s_win_enable[sy * SCREEN_W + sx] & (1 << 4))) continue; /* 窗口屏蔽 */
                    s_fb[sy * SCREEN_W + sx] = rgb555(((const u16 *)gPalram)[0x100 + palIdx]);
                    s_layer[sy * SCREEN_W + sx] = 5;
                }
            }
        } else {
            /* 普通精灵 */
            for (int oy = 0; oy < h; oy++) {
                int sy = y + oy;
                if (sy < 0 || sy >= SCREEN_H) continue;
                for (int ox = 0; ox < w; ox++) {
                    int sx = x + ox;
                    if (sx < 0 || sx >= SCREEN_W) continue;
                    int tx = hflip ? (w - 1 - ox) : ox;
                    int ty = vflip ? (h - 1 - oy) : oy;
                    u8 cidx = obj_tile_px(tile, tx, ty, w, is256, obj_1d);
                    if (cidx == 0) continue;
                    u32 palIdx = is256 ? cidx : pal * 16 + cidx;
                    if (!(s_win_enable[sy * SCREEN_W + sx] & (1 << 4))) continue; /* 窗口屏蔽 */
                    s_fb[sy * SCREEN_W + sx] = rgb555(((const u16 *)gPalram)[0x100 + palIdx]);
                    s_layer[sy * SCREEN_W + sx] = 5;
                }
            }
        }
    }
}

/* 颜色混合（BLDCNT/BLDALPHA/BLDY）：alpha / brighten / darken */
static void apply_blend(void) {
    u16 bldcnt = io16(0x050);
    u32 bldmode = (bldcnt >> 6) & 3;
    if (bldmode == 0) return;

    u32 firstMask = bldcnt & 0x3F;          /* bit0-5: BG0-3,OBJ,BD */
    u16 bldalpha = io16(0x052);
    u32 eva = bldalpha & 0x1F;              /* 0-16 */
    u32 evb = (bldalpha >> 8) & 0x1F;
    u16 bldy = io16(0x054);
    u32 evy = bldy & 0x1F;

    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) {
        u8 layer = s_layer[i];
        u32 layerBit;
        if (layer == 0)      layerBit = 1 << 5;        /* BD 背景 */
        else if (layer == 5) layerBit = 1 << 4;        /* OBJ */
        else                 layerBit = 1 << (layer - 1); /* BG0-3 */

        if (!(firstMask & layerBit)) continue;         /* 非第一目标 */

        u32 first = s_framebuffer[i];
        u32 r1 = (first & 0xFF) >> 3;
        u32 g1 = ((first >> 8) & 0xFF) >> 3;
        u32 b1 = ((first >> 16) & 0xFF) >> 3;
        u32 r, g, b;

        if (bldmode == 2 || bldmode == 3) {
            /* brighten: first+(31-first)*EVY/16；darken: first-first*EVY/16 */
            if (bldmode == 2) {
                r = r1 + (31 - r1) * evy / 16;
                g = g1 + (31 - g1) * evy / 16;
                b = b1 + (31 - b1) * evy / 16;
            } else {
                r = r1 - r1 * evy / 16;
                g = g1 - g1 * evy / 16;
                b = b1 - b1 * evy / 16;
            }
        } else {
            /* alpha: (first*EVA + second*EVB)/16，第二目标取背景快照 */
            u32 second = s_bg_fb[i];
            u32 r2 = (second & 0xFF) >> 3;
            u32 g2 = ((second >> 8) & 0xFF) >> 3;
            u32 b2 = ((second >> 16) & 0xFF) >> 3;
            r = (r1 * eva + r2 * evb) / 16;
            g = (g1 * eva + g2 * evb) / 16;
            b = (b1 * eva + b2 * evb) / 16;
        }
        s_framebuffer[i] = (0xFFu << 24) | (b << 19) | (g << 11) | (r << 3);
    }
}

/* 渲染单个 BG（按 mode 判断仿射/文字） */
static void render_bg_layer(int bg) {
    u32 mode = io16(0x000) & 7;
    int is_affine = (mode == 1 && bg == 2) || (mode == 2 && (bg == 2 || bg == 3));
    if (is_affine)
        render_affine_bg(bg);
    else
        render_text_bg(bg);
}

/* 渲染所有 BG（优先级 3→0），写到当前目标 s_fb */
static void render_all_bgs(u16 dispcnt, u32 mode) {
    if (mode >= 3) {
        render_bitmap_bg(mode);
        return;
    }
    for (int prio = 3; prio >= 0; prio--) {
        for (int bg = 3; bg >= 0; bg--) {
            if (!(dispcnt & (DCNT_BG0 << bg))) continue;
            if ((io16(0x008 + bg * 2) & 3) != (u32)prio) continue;
            render_bg_layer(bg);
        }
    }
}

/* 窗口范围判断（a<=v<b；若 b<a 则反转成 v>=a 或 v<b） */
static inline int win_in_range(int v, int a, int b) {
    if (a <= b) return v >= a && v < b;
    return v >= a || v < b;
}

/* OBJ 窗口：精灵非透明像素 → 窗口掩码（只处理普通精灵，仿射窗口罕见） */
static void render_obj_window_mask(u8 objWin) {
    u16 dispcnt = io16(0x000);
    int obj_1d = (dispcnt & DCNT_OBJ_1D) != 0;
    static const u8 widths[3][4] = { {8,16,32,64},{16,32,32,64},{8,8,16,32} };
    static const u8 heights[3][4] = { {8,16,32,64},{8,8,16,32},{16,32,32,64} };
    for (int i = 127; i >= 0; i--) {
        const u16 *oam = (const u16 *)gOam + i * 4;
        u16 a0 = oam[0], a1 = oam[1], a2 = oam[2];
        int y = a0 & 0xFF;
        int x = a1 & 0x1FF;
        if ((a0 >> 8) & 1) continue;         /* 仿射跳过 */
        u32 blend = (a0 >> 10) & 3;
        if (blend == 3) continue;
        u32 shape = (a0 >> 14) & 3;
        if (shape >= 3) continue;
        u32 is256 = (a0 >> 13) & 1;
        u32 hflip = (a1 >> 12) & 1;
        u32 vflip = (a1 >> 13) & 1;
        u32 sizeBits = (a1 >> 14) & 3;
        u32 tile = a2 & 0x3FF;
        int w = widths[shape][sizeBits];
        int h = heights[shape][sizeBits];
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
                if (obj_tile_px(tile, tx, ty, w, is256, obj_1d) == 0) continue;
                s_win_enable[sy * SCREEN_W + sx] = objWin;
            }
        }
    }
}

/* 计算每像素的窗口启用掩码（bit0-3=BG0-3, bit4=OBJ）
 * 优先级：窗0 > 窗1 > OBJ窗口 > 窗外 */
static void compute_window_mask(u16 dispcnt) {
    int en0 = (dispcnt >> 13) & 1;
    int en1 = (dispcnt >> 14) & 1;
    int enObj = (dispcnt >> 15) & 1;
    if (!en0 && !en1 && !enObj) {
        for (int i = 0; i < SCREEN_W * SCREEN_H; i++) s_win_enable[i] = 0x1F;
        return;
    }
    u16 winin = io16(0x048);
    u16 winout = io16(0x04A);
    u8 in0 = winin & 0x1F;
    u8 in1 = (winin >> 8) & 0x1F;
    u8 out = winout & 0x1F;
    u8 objWin = (winout >> 8) & 0x1F;

    /* 1. 默认窗外 */
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) s_win_enable[i] = out;

    /* 2. OBJ 窗口（最低优先级） */
    if (enObj) render_obj_window_mask(objWin);

    u16 h0 = io16(0x040), v0 = io16(0x044);
    u16 h1 = io16(0x042), v1 = io16(0x046);
    int x10 = h0 & 0xFF, x20 = (h0 >> 8) & 0xFF;
    int y10 = v0 & 0xFF, y20 = (v0 >> 8) & 0xFF;
    int x11 = h1 & 0xFF, x21 = (h1 >> 8) & 0xFF;
    int y11 = v1 & 0xFF, y21 = (v1 >> 8) & 0xFF;

    /* 3. 窗1，4. 窗0（逐级覆盖） */
    for (int y = 0; y < SCREEN_H; y++) {
        for (int x = 0; x < SCREEN_W; x++) {
            if (en1 && win_in_range(x, x11, x21) && win_in_range(y, y11, y21))
                s_win_enable[y * SCREEN_W + x] = in1;
            if (en0 && win_in_range(x, x10, x20) && win_in_range(y, y10, y20))
                s_win_enable[y * SCREEN_W + x] = in0;
        }
    }
}

void ppu_render(void) {
    u16 dispcnt = io16(0x000);
    u32 mode = dispcnt & 7;

    /* 背景色 = BG 调色板[0] */
    u32 backdrop = rgb555(((const u16 *)gPalram)[0]);
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) { s_framebuffer[i] = backdrop; s_layer[i] = 0; }

    if (dispcnt & DCNT_BLANK) return;

    compute_window_mask(dispcnt);

    /* alpha 混合需要背景快照（第二目标），单独渲染背景到 s_bg_fb */
    u16 bldcnt = io16(0x050);
    if (((bldcnt >> 6) & 3) == 1) {
        s_fb = s_bg_fb;
        for (int i = 0; i < SCREEN_W * SCREEN_H; i++) s_bg_fb[i] = backdrop;
        render_all_bgs(dispcnt, mode);
        s_fb = s_framebuffer;
    }

    /* 主渲染：BG 与 OBJ 按优先级交叉（3 最底，0 最顶；同优先级 BG 编号小的在上） */
    if (mode >= 3) {
        u32 bg2prio = io16(0x00A) & 3;
        for (int prio = 3; prio >= 0; prio--) {
            if ((u32)prio == bg2prio) render_bitmap_bg(mode);
            if (dispcnt & DCNT_OBJ) render_sprites(prio);
        }
    } else {
        for (int prio = 3; prio >= 0; prio--) {
            for (int bg = 3; bg >= 0; bg--) {
                if (!(dispcnt & (DCNT_BG0 << bg))) continue;
                if ((io16(0x008 + bg * 2) & 3) != (u32)prio) continue;
                render_bg_layer(bg);
            }
            if (dispcnt & DCNT_OBJ) render_sprites(prio);
        }
    }

    apply_blend();
}

u32 *ppu_get_framebuffer(void) {
    return s_framebuffer;
}
