#include <string.h>
#include "types.h"
#include "aos_memory.h"
#include "gba/memory.h"
#include "gba/display.h"

/*
 * AoS 软件 PPU。
 * 读取 gRegBase（PPU 寄存器）、gVram、gPalram、gOam，渲染一帧到 RGBA8 帧缓冲。
 * Mode 0–2 按窗口区间输出，复杂 Alpha 混合及 OBJ 窗口保留逐像素合成。
 */

#define SCREEN_W 240
#define SCREEN_H 160

#ifdef AOS_STEREO
#include "stereo.h"
#ifndef AOS_PPU_TEST
#include "save_point_prompt.h"
#endif
static u32 left_frame[SCREEN_W * SCREEN_H], right_frame[SCREEN_W * SCREEN_H];
static u32 *s_framebuffer = left_frame;
static int disparity[4], right_eye, paired;
static u16 right_source[SCREEN_W * SCREEN_H];

static int level, far_eighths, title_eighths, rendered_eighths;
static float slider_sample;
float stereo_slider_sample(void) { return slider_sample; }
int stereo_active_eighths(void) { return rendered_eighths; }
int stereo_active_depth(void) { return (title_eighths || disparity[3]) ? level : 0; }
u32 *stereo_right_buffer(void) { return (title_eighths || disparity[3]) ? right_frame : NULL; }

#ifdef AOS_PPU_TEST
void stereo_test_layers(int mid, int far)
{
    title_eighths = 0;
    far_eighths = far * 8;
    disparity[2] = mid;
    disparity[3] = far;
}
void stereo_test_title(int q)
{
    stereo_test_layers(0, 0);
    title_eighths = q;
}
void stereo_test_eighths(int value) { far_eighths = value; }
#else
static int save_prompt_active(void)
{
    for (int i = 2; i < 0xD0; ++i) {
        const struct EwramData_EntityData *e = &gEwramData->entityData[i];
        /* SavePointUpdate 的 SHOW_PROMPT、PROMPT 和 CLOSE_PROMPT。 */
        if (e->updateFunc == SavePointUpdate && e->state >= 1 && e->state <= 3)
            return 1;
    }
    return 0;
}

void stereo_prepare(float slider)
{
    struct GameState *g = &gEwramData->gameState;
    slider_sample = slider;
    level = stereo_level(slider, level);
    unsigned display = *(volatile u16 *)gRegBase;
    disparity[2] = disparity[3] = 0;
    if (stereo_title_visible(gEwramData->gameMode, gEwramData->gameModeUpdateStage, display)) {
        title_eighths = level ? stereo_eighths(slider, title_eighths) : 0;
        return;
    }
    title_eighths = 0;
    unsigned flags = g->stateFlags;
    if (level && (flags & STATE_EVENT_RUNNING) && !(flags & STATE_DOOR_ACTIVE) &&
        gEwramData->gameMode == GAME_MODE_IN_GAME && g->subMode == 1)
        flags = stereo_event_flags(flags, save_prompt_active());
    else
        flags = stereo_event_flags(flags, 0);
    int depth = stereo_depth(level, gEwramData->gameMode, g->subMode, gEwramData->paused,
                             flags, display);
    if (!level) far_eighths = 0;
    if (!depth || !g->currentRoomDefinition) return;
    const struct RoomBgLayerDefinition *layers = g->currentRoomDefinition->bgLayers;
    if (!layers || layers[2].layer != 31) return;
    far_eighths = g->currentArea == AREA_RESERVOIR ? depth * 8
                  : stereo_eighths(slider, far_eighths);
    disparity[3] = stereo_far_pixels(far_eighths);
    /* BG1 始终为碰撞平面。只移动已知的中景排序层，水面和特殊效果不移动。 */
    if ((layers[1].layer == 23 || layers[1].layer == 27) &&
        !(*(volatile u16 *)(gRegBase + 0x50) & 4))
        disparity[2] = depth >= 3 ? 1 : 0;
}
#endif
#else
static u32 s_framebuffer[SCREEN_W * SCREEN_H];
#endif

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
typedef struct { u8 index, priority, semi, pad; } ObjPixel;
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

static u32 bg_rgba[2][256];
/* 半透明 OBJ 混合需要未调亮/压暗的底色。高字节为 BG 编号 + 1，零表示底色。 */
static u16 bg_source[SCREEN_W * SCREEN_H];
static unsigned fade_targets;

static u16 shade(u16 color, int effect, int fade) {
    if (effect == 2) return color + mix555(0x7FFF - color, 0, fade, 0);
    return color - mix555(color, 0, fade, 0);
}

/* WIN0/WIN1 各最多两个水平边界。全宽窗口和无窗口时每行只有一个区间。 */
static u8 line_edges[SCREEN_H][5];
static const s16 *win1_lines;

void aos_set_win1_lines(const s16 *lines) {
    win1_lines = lines;
}

static void add_edge(u8 *edges, unsigned x) {
    if (!x || x >= SCREEN_W) return;
    int i = 0;
    while (edges[i] < x) ++i;
    if (edges[i] == x) return;
    for (int j = 4; j > i; --j) edges[j] = edges[j - 1];
    edges[i] = x;
}

/* 水面和传送门只有 BG2 一个 Alpha 前景层。按优先级绘制到该层时，底下最近的 BG/OBJ 已确定。 */
static unsigned water_targets;
static int water_a, water_b;
/* 混合前景和底色索引，完整键区分 BG 和 OBJ 调色板。 */
static struct { unsigned key; u32 rgba; } water_cache[256];

static inline u32 water_pixel(unsigned src, unsigned idx) {
    unsigned slot = src & 255;
    unsigned key = (src << 8) | idx;
    unsigned hash = slot ^ ((idx * 17) & 255);
    if (water_cache[hash].key == key) return water_cache[hash].rgba;
    unsigned layer = src ? (src >> 8) - 1 : BACKDROP;
    const u16 *pal = (const u16 *)gPalram;
    if (!(water_targets & (1u << layer))) return bg_rgba[0][idx];
    if (layer == OBJ_LAYER) slot += 256;
    u32 color = rgb555(mix555(pal[idx], pal[slot], water_a, water_b));
    water_cache[hash].key = key;
    water_cache[hash].rgba = color;
    return color;
}

static inline void bg_pixel(int pos, int bg, unsigned idx, int direct, const u32 *colors) {
    if (direct == 3) {
        s_framebuffer[pos] = colors ? colors[idx] : water_pixel(bg_source[pos], idx);
#ifdef AOS_STEREO
        if (paired)
            right_frame[pos] = colors || right_source[pos] == bg_source[pos]
                             ? s_framebuffer[pos] : water_pixel(right_source[pos], idx);
#endif
    } else if (direct) {
        s_framebuffer[pos] = colors[idx];
#ifdef AOS_STEREO
        if (paired && !disparity[bg]) {
            right_frame[pos] = colors[idx];
            if (direct == 2) right_source[pos] = ((bg + 1) << 8) | idx;
        }
        if (paired && right_eye) {
            if (direct == 2) right_source[pos] = ((bg + 1) << 8) | idx;
            return;
        }
#endif
        if (direct == 2) bg_source[pos] = ((bg + 1) << 8) | idx;
    } else {
        put(pos, bg, ((const u16 *)gPalram)[idx], 0);
    }
}

/* 在调用点按 direct 常量展开，避免在瓦片像素循环内判断渲染路径。 */
static inline __attribute__((always_inline)) void render_text_bg(int bg, int direct) {
    u16 bgcnt = io16(0x008 + bg * 2);
    u32 charBase = (bgcnt >> 2) & 3;
    u32 screenBase = (bgcnt >> 8) & 0x1F;
    u32 is256 = (bgcnt >> 7) & 1;
    u32 size = (bgcnt >> 14) & 3;
    u32 width = (size & 1) ? 512 : 256;
    u32 height = (size & 2) ? 512 : 256;

    const u8 *map = gVram + screenBase * 0x800;
    const u8 *tiles = gVram + charBase * 0x4000;

#ifdef AOS_STEREO
    /* 远景落在屏幕后方，左眼取右侧样本，右眼取左侧样本。 */
    int shift = right_eye ? -(disparity[bg] / 2) : (disparity[bg] + 1) / 2;
#else
    const int shift = 0;
#endif
    u32 tileW = width >> 3;         /* 瓦片列数（32 或 64） */
    u32 hBlocks = tileW >> 5;       /* 水平 screen block 数（1 或 2） */

    for (int y = 0; y < SCREEN_H; y++) {
        /* 每扫描行读滚动值：HBlank DMA 控制时取 source[y%count]（波浪滚动） */
        s32 hofs = hblank_scroll(0x010 + bg * 4, y);
        s32 vofs = hblank_scroll(0x012 + bg * 4, y);
        hofs += shift;
        u32 mapY = (u32)(y + vofs) & (height - 1);
        u32 tileY = mapY >> 3;
        u32 py = mapY & 7;
        const u16 *mapRow = (const u16 *)map + (tileY >> 5) * hBlocks * 1024
                            + (tileY & 31) * 32;
        unsigned x = 0;
        for (unsigned span = 0; x < SCREEN_W; ++span) {
            unsigned end = direct ? line_edges[y][span] : SCREEN_W;
            unsigned flags = direct ? mask[y * SCREEN_W + x] : 63;
            if (!(flags & (1 << bg))) {
                x = end;
                continue;
            }
            const u32 *colors = bg_rgba[(flags & 32) && (fade_targets & (1 << bg))];
            /* WIN0/WIN1 可以只关闭区间内的颜色效果，仍保留 BG2。 */
            if (direct == 3 && (flags & 32)) colors = NULL;
            /* 仅延伸该层的边缘像素，禁止读入屏外尚未更新的地图列。 */
            unsigned limit = end;
            if (shift > 0 && end > (unsigned)(SCREEN_W - shift)) limit = SCREEN_W - shift;
            while (x < end) {
                int edge = shift && ((int)x + shift < 0 || (int)x + shift >= SCREEN_W);
                /* 裁切边缘走下方通用路径，中间按连续地图块读取完整 4bpp 瓦片。 */
                if (direct && !is256 && !edge && !((x + hofs) & 7) && x + 8 <= limit) {
                    unsigned tx = ((x + hofs) & (width - 1)) >> 3;
                    const u16 *entryp = mapRow + (tx >> 5) * 1024 + (tx & 31);
                    unsigned n = (limit - x) / 8;
                    if (n > 32 - (tx & 31)) n = 32 - (tx & 31);
                    for (; n; --n, x += 8) {
                        unsigned entry = *entryp++;
                        unsigned row = (entry & 0x800) ? 7 - py : py;
                        u32 pixels;
                        memcpy(&pixels, tiles + (entry & 1023) * 32 + row * 4, 4);
                        if (!pixels) continue;
                        unsigned bank = (entry >> 12) * 16;
                        unsigned flip = (entry & 0x400) ? 7 : 0;
                        #pragma GCC unroll 8
                        for (unsigned j = 0; j < 8; ++j) {
                            unsigned idx = (pixels >> (4 * j)) & 15;
                            if (idx) bg_pixel(y * SCREEN_W + x + (j ^ flip), bg, bank + idx, direct, colors);
                        }
                    }
                    continue;
                }
                int sample = (int)x + hofs;
                if (edge) sample = hofs - shift + (shift < 0 ? 0 : SCREEN_W - 1);
                u32 mapX = (u32)sample & (width - 1);
                u32 tileX = mapX >> 3;
                u16 entry = mapRow[(tileX >> 5) * 1024 + (tileX & 31)];
                unsigned row = (entry & 0x800) ? 7 - py : py;
                unsigned start = mapX & 7;
                unsigned count = 8 - start;
                if (edge) count = 1;
                else if (count > limit - x) count = limit - x;
                unsigned tileRow = (entry & 1023) * 8 + row;
                unsigned bank = is256 ? 0 : (entry >> 12) * 16;
                unsigned flip = (entry & 0x400) ? 7 : 0;
                int pos = y * SCREEN_W + x;
                x += count;
                if (is256) {
                    /* 8bpp 高编号瓦片可能越过显存，整行按透明处理。 */
                    unsigned offset = charBase * 0x4000u + tileRow * 8u;
                    if (offset >= AOS_VRAM_SIZE) continue;
                    const u8 *pixels = gVram + offset;
                    for (unsigned j = 0; j < count; ++j) {
                        u8 idx = pixels[(start + j) ^ flip];
                        if (!idx) continue;
                        bg_pixel(pos + j, bg, bank + idx, direct, colors);
                    }
                } else {
                    u32 pixels;
                    memcpy(&pixels, tiles + tileRow * 4, sizeof(pixels));
                    if (!pixels) continue;
                    #pragma GCC unroll 8
                    for (unsigned j = 0; j < count; ++j) {
                        unsigned idx = (pixels >> (4 * ((start + j) ^ flip))) & 15;
                        if (!idx) continue;
                        bg_pixel(pos + j, bg, bank + idx, direct, colors);
                    }
                }
            }
        }
    }
}

/* BG3 是最底层且整屏可见时，合并底色清屏和 BG3 绘制。缓存只保存索引。 */
static int draw_bg3_base(u16 display) {
#ifdef AOS_STEREO
    if (disparity[3] && !paired) return 0;
#endif
    u16 cnt = io16(0x0E);
    if (!(display & DCNT_BG3) || (cnt & 0xC083) != 3) return 0;
    if ((display & 0xE000) && !(io16(0x4A) & 8)) return 0;
    if ((display & DCNT_WIN0) && !(io16(0x48) & 8)) return 0;
    if ((display & DCNT_WIN1) && !(io16(0x48) & 0x800)) return 0;
    if (s_hblank_src && (s_hblank_dst == (u16 *)(gRegBase + 0x1C) ||
                         s_hblank_dst == (u16 *)(gRegBase + 0x1E))) return 0;
    unsigned x0 = io16(0x1C), y0 = io16(0x1E);
    if ((x0 | y0) & 7) return 0;

    static struct { u16 entry; u8 data[32]; } last[SCREEN_H / 8][SCREEN_W / 8];
    static u8 indices[SCREEN_H * SCREEN_W];
    const u16 *map = (const u16 *)(gVram + ((cnt >> 8) & 31) * 0x800);
    const u8 *tiles = gVram + ((cnt >> 2) & 3) * 0x4000;
    for (unsigned y = 0; y < SCREEN_H / 8; ++y) {
        const u16 *row = map + (((y0 / 8 + y) & 31) * 32);
        for (unsigned x = 0; x < SCREEN_W / 8; ++x) {
            u16 entry = row[(x0 / 8 + x) & 31];
            const u8 *data = tiles + (entry & 1023) * 32;
            if (last[y][x].entry == entry && !memcmp(last[y][x].data, data, 32)) continue;
            last[y][x].entry = entry;
            memcpy(last[y][x].data, data, 32);
            for (unsigned j = 0; j < 8; ++j) {
                u8 *out = indices + (8 * y + j) * SCREEN_W + 8 * x;
                u32 pixels;
                memcpy(&pixels, data + ((entry & 0x800) ? 7 - j : j) * 4, 4);
                for (unsigned k = 0; k < 8; ++k) {
                    unsigned idx = (pixels >> (4 * k)) & 15;
                    out[(entry & 0x400) ? 7 - k : k] = idx ? (entry >> 12) * 16 + idx : 0;
                }
            }
        }
    }
    for (unsigned i = 0; i < sizeof(indices); ++i) {
        unsigned idx = indices[i];
        s_framebuffer[i] = bg_rgba[0][idx];
        bg_source[i] = idx ? (4 << 8) | idx : 0;
    }
    return 1;
}

#ifdef AOS_STEREO
/* BG3 无遮罩且处于最低优先级时，整行平移可复用同一份解码结果。
 * 两眼独立保留背景索引，供后续 BG2 水面混色。 */
static inline u32 mix_eighths(u32 a, u32 b, unsigned f) {
    const u32 rb = 0x00FF00FF;
    u32 red_blue = ((a & rb) * (8 - f) + (b & rb) * f) >> 3;
    u32 green = ((a & 0xFF00) * (8 - f) + (b & 0xFF00) * f) >> 3;
    return 0xFF000000 | (red_blue & rb) | (green & 0xFF00);
}

static void split_base(int water) {
    unsigned q = water ? disparity[3] * 8 : far_eighths;
    rendered_eighths = q;
    unsigned whole = q / 8, fraction = q % 8;
    unsigned l = (whole + 1) / 2, r = whole / 2;
    for (int y = 0; y < SCREEN_H; ++y) {
        unsigned start = y * SCREEN_W;
        u32 *a = left_frame + start, *b = right_frame + start;
        memcpy(b + r, a, (SCREEN_W - r) * sizeof(*a));
        for (unsigned x = 0; x < r; ++x) b[x] = a[0];
        memmove(a, a + l, (SCREEN_W - l) * sizeof(*a));
        for (unsigned x = SCREEN_W - l; x < SCREEN_W; ++x) a[x] = a[SCREEN_W - 1];
        /* 相邻整数视差只有一只眼改变采样位置。覆盖前先读相邻像素。 */
        if (fraction) {
            if (whole & 1) {
                for (int x = SCREEN_W - 1; x > 0; --x)
                    b[x] = mix_eighths(b[x], b[x - 1], fraction);
            } else {
                for (int x = 0; x < SCREEN_W - 1; ++x)
                    a[x] = mix_eighths(a[x], a[x + 1], fraction);
            }
        }
        if (!water) continue;
        u16 *c = bg_source + start, *d = right_source + start;
        memcpy(d + r, c, (SCREEN_W - r) * sizeof(*c));
        for (unsigned x = 0; x < r; ++x) d[x] = c[0];
        memmove(c, c + l, (SCREEN_W - l) * sizeof(*c));
        for (unsigned x = SCREEN_W - l; x < SCREEN_W; ++x) c[x] = c[SCREEN_W - 1];
    }
}
#endif

/* Mode 1/2 的 256×256 旋转底图。只缓存索引，调色板、位置和矩阵仍逐帧读取。 */
static u8 affine_pixels[256 * 256];
static void prepare_affine_pixels(const u8 *map, const u8 *tiles) {
    static u8 last_map[32 * 32], last_tiles[256 * 64];
    if (!memcmp(last_map, map, sizeof(last_map)) &&
        !memcmp(last_tiles, tiles, sizeof(last_tiles))) return;
    memcpy(last_map, map, sizeof(last_map));
    memcpy(last_tiles, tiles, sizeof(last_tiles));
    for (unsigned i = 0; i < 32 * 32; ++i) {
        const u8 *src = tiles + map[i] * 64;
        u8 *dst = affine_pixels + (i / 32) * 8 * 256 + (i % 32) * 8;
        for (int row = 0; row < 8; ++row)
            memcpy(dst + row * 256, src + row * 8, 8);
    }
}

/* 仿射背景（Mode1 BG2 / Mode2 BG2,BG3）：8 位瓦片入口 + 旋转缩放变换 */
static inline __attribute__((always_inline)) void render_affine_bg(int bg, int direct) {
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

#ifdef AOS_STEREO
    /* 沿屏幕水平轴偏移半个总视差，旋转时同时修正两个纹理坐标。 */
    if (bg == 2 && title_eighths) {
        int offset = right_eye ? -title_eighths : title_eighths;
        refX += pa * offset / 16;
        refY += pc * offset / 16;
    }
#endif

    if (direct == 1 && extent == 256 && !(io16(0) & 0x6000) && mask[0] == 63) {
        prepare_affine_pixels(map, tiles);
        const u32 *colors = bg_rgba[!!(fade_targets & (1 << bg))];
        for (int y = 0; y < SCREEN_H; ++y) {
            u32 sx = refX + pb * y, sy = refY + pd * y;
            u32 *out = s_framebuffer + y * SCREEN_W;
            #pragma GCC unroll 4
            for (int x = 0; x < SCREEN_W; ++x, sx += pa, sy += pc) {
                if (!wrap && ((sx | sy) >> 16)) continue;
                u8 idx = affine_pixels[(sy & 0xFF00) | ((sx >> 8) & 255)];
                if (idx) out[x] = colors[idx];
            }
        }
        return;
    }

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
            int pos = y * SCREEN_W + x;
            if (direct && !(mask[pos] & (1 << bg))) continue;
            int shaded = (fade_targets & (1 << bg)) && (mask[pos] & 32);
            bg_pixel(pos, bg, idx, direct, bg_rgba[shaded]);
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
/* Restrict object-layer merging to scanline ranges containing visible texels. */
static int has_semi, has_obj_window;
#ifdef AOS_PPU_TEST
int ppu_force_composite;
#endif
unsigned ppu_path_flags;
static u8 objLeft[4][SCREEN_H], objRight[4][SCREEN_H];

static u32 obj_rgba[256];

/* 无需裁切的不透明 OBJ 按优先级直接画到输出，省去 OBJ 中间帧及逐行合成。 */
static int can_draw_objects(u16 display, u16 control) {
    /* 窗口不裁切 OBJ 时可直接画。亮度效果还需要逐区间检查颜色开关。 */
    if (display & 0x6000) {
        if ((control & 0xC0) != 0x40 || !(io16(0x4A) & 16)) return 0;
        if ((display & DCNT_WIN0) && !(io16(0x48) & 16)) return 0;
        if ((display & DCNT_WIN1) && !(io16(0x48) & (16 << 8))) return 0;
    }
    if ((display & DCNT_WINOBJ) && (io16(0x4A) & 63) != 63) return 0;
    for (int i = 0; i < 128; ++i) {
        u16 a0 = ((const u16 *)gOam)[i * 4];
        if ((a0 & 0x300) == 0x200) continue;
        if ((a0 & 0xC00) == 0x800 && (display & DCNT_WINOBJ)) return 0;
        if ((a0 & 0xC00) == 0x400) {
            if (control & 0x3F00) return 0;
            has_semi = 1;
        }
    }
    return 1;
}

static inline void store_sprite(int pos, unsigned index, int keep_source) {
    u32 color = obj_rgba[index];
    u16 source = ((OBJ_LAYER + 1) << 8) | index;
    s_framebuffer[pos] = color;
    if (keep_source) bg_source[pos] = source;
#ifdef AOS_STEREO
    if (paired) {
        right_frame[pos] = color;
        if (keep_source) right_source[pos] = source;
    }
#endif
}

static inline __attribute__((always_inline)) void render_sprites(int pass, int keep_source) {
    u16 dispcnt = io16(0x000);
    int obj_1d = (dispcnt & DCNT_OBJ_1D) != 0;

    /* 从后往前绘制（OAM 顺序决定同优先级时的覆盖） */
    for (int i = 127; i >= 0; i--) {
        const u16 *oam = (const u16 *)gOam + i * 4;
        u16 a0 = oam[0], a1 = oam[1], a2 = oam[2];
        if (pass >= 0 && ((a2 >> 10) & 3) != pass) continue;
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
        if (mode == 1) has_semi = 1;

        /* 屏幕坐标（GBA 用 512x256 虚拟坐标，超出则包裹） */
        if (x >= 256) x -= 512;
        if (y >= SCREEN_H) y -= 256;

        int bw = affine && doubleSize ? 2 * w : w;
        int bh = affine && doubleSize ? 2 * h : h;
        const s16 *matrix = (const s16 *)gOam + ((a1 >> 9) & 31) * 16;
        unsigned priority = (a2 >> 10) & 3;
        int left = x < 0 ? 0 : x;
        int right = x + bw > SCREEN_W ? SCREEN_W : x + bw;
        if (left >= right || y + bh <= 0 || y >= SCREEN_H) continue;
        /* 每行只计算一次裁剪后的起点，沿扫描线按 8.8 定点增量采样。 */
        int stepX = affine ? matrix[3] : (hflip ? -256 : 256);
        int stepY = affine ? matrix[11] : 0;
        int dx = left - x - bw / 2;
        for (int oy = y < 0 ? -y : 0; oy < bh && y + oy < SCREEN_H; oy++) {
            int sy = y + oy;
            if (pass < 0 && mode != 2) {
                if (left < objLeft[priority][sy]) objLeft[priority][sy] = left;
                if (right > objRight[priority][sy]) objRight[priority][sy] = right;
            }
            /* 普通 4bpp OBJ 每次读取一整行 8 个像素，空行无需逐点解码。 */
            if (!affine && !is256 && mode != 2) {
                int ty = vflip ? h - 1 - oy : oy;
                unsigned row = tile + (ty >> 3) * (obj_1d ? w >> 3 : 32);
                for (int ox = 0; ox < w; ox += 8) {
                    int sx = x + ox;
                    if (sx <= -8 || sx >= SCREEN_W) continue;
                    unsigned unit = row + ((hflip ? w - 8 - ox : ox) >> 3);
                    unsigned offset = (unit & 1023) * 32 + (ty & 7) * 4;
                    u32 pixels;
                    memcpy(&pixels, gVram + 0x10000 + offset, sizeof(pixels));
                    if (!pixels) continue;
                    /* 完整精灵行按固定移位展开，翻转只改变输出位置。 */
                    if (pass >= 0 && sx >= 0 && sx + 8 <= SCREEN_W) {
                        unsigned start = sy * SCREEN_W + sx;
                        unsigned flip = hflip ? 7 : 0;
                        #pragma GCC unroll 8
                        for (unsigned j = 0; j < 8; ++j) {
                            unsigned idx = (pixels >> (4 * j)) & 15;
                            if (!idx) continue;
                            unsigned pos = start + (j ^ flip);
                            store_sprite(pos, (pal * 16 + idx), keep_source);
                        }
                        continue;
                    }
                    int end = sx + 8 > SCREEN_W ? SCREEN_W - sx : 8;
                    for (int j = sx < 0 ? -sx : 0; j < end; ++j) {
                        unsigned idx = (pixels >> (4 * (hflip ? 7 - j : j))) & 15;
                        int pos = sy * SCREEN_W + sx + j;
                        if (!idx) continue;
                        if (pass >= 0) {
                            unsigned index = pal * 16 + idx;
                            store_sprite(pos, index, keep_source);
                        } else if (priority <= objects[pos].priority)
                            objects[pos] = (ObjPixel){pal * 16 + idx, priority, mode == 1, 0};
                    }
                }
                continue;
            }
            int dy = oy - bh / 2;
            int srcX = affine ? w * 128 + stepX * dx + matrix[7] * dy
                              : (hflip ? w - 1 - (left - x) : left - x) * 256;
            int srcY = affine ? h * 128 + stepY * dx + matrix[15] * dy
                              : (vflip ? h - 1 - oy : oy) * 256;
            for (int sx = left; sx < right; ++sx, srcX += stepX, srcY += stepY) {
                unsigned tx = (unsigned)srcX >> 8, ty = (unsigned)srcY >> 8;
                if (tx >= (unsigned)w || ty >= (unsigned)h) continue;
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
                if (pass >= 0) {
                    store_sprite(pos, palIdx, keep_source);
                } else if (mode == 2) {
                    u8 inside = (io16(0x04A) >> 8) & 63;
                    if (mask[pos] != inside) has_obj_window = 1;
                    mask[pos] = inside;
                } else if (((a2 >> 10) & 3) <= objects[pos].priority) {
                    objects[pos] = (ObjPixel){palIdx, priority, mode == 1, 0};
                }
            }
        }
    }
}

#ifdef AOS_3DS
extern void frame_mark(void);
#else
#define frame_mark() ((void)0)
#endif

#ifdef AOS_STEREO
#define PPU_MARK() do { if (!right_eye) frame_mark(); } while (0)
#else
#define PPU_MARK() frame_mark()
#endif

static void render_eye(void) {
    u16 dispcnt = io16(0x000);
    u32 mode = dispcnt & 7;

    u16 backdrop = ((const u16 *)gPalram)[0];
    if (dispcnt & DCNT_BLANK) {
        ppu_path_flags = 0;
        for (int i = 0; i < SCREEN_W * SCREEN_H; i++) s_framebuffer[i] = rgb555(0x7FFF);
        PPU_MARK();
        PPU_MARK();
        return;
    }
    u16 control = io16(0x050), alpha = io16(0x052);
    int fade = clamp16(io16(0x054) & 31), effect = (control >> 6) & 3;
    /* 所有层完全同色且没有窗口或半透明第二目标时，直接输出淡变终点。 */
    if (mode <= 2 && !(dispcnt & 0xE000) && fade == 16 && effect >= 2 &&
        (control & 0x3F3F) == 0x3F
#ifdef AOS_PPU_TEST
        && !ppu_force_composite
#endif
    ) {
        ppu_path_flags = 8;
        u32 color = rgb555(effect == 2 ? 0x7FFF : 0);
        for (int i = 0; i < SCREEN_W * SCREEN_H; ++i) s_framebuffer[i] = color;
        PPU_MARK();
        PPU_MARK();
        return;
    }
    /* 半透明 OBJ 即使在普通模式下也可能使用第二目标层。 */
    int blend = (control & 0x3F00) && effect == 1 && (control & 63);
    int brightness = effect >= 2 && fade && (control & 63);
    fade_targets = brightness ? control & 63 : 0;
    has_semi = has_obj_window = 0;
    int bg2_alpha = mode == 0 && blend && (control & 63) == 4;
    int draw_objects = (dispcnt & DCNT_OBJ) && mode <= 2 &&
                       (!blend || bg2_alpha) && can_draw_objects(dispcnt, control);
#ifdef AOS_PPU_TEST
    if (ppu_force_composite) draw_objects = 0;
#endif
    memset(mask, (dispcnt & 0xE000) ? io16(0x04A) & 63 : 63, sizeof(mask));
    if (draw_objects) {
        for (int i = 0; i < 256; ++i) {
            u16 c = ((const u16 *)gPalram)[256 + i];
            obj_rgba[i] = rgb555((fade_targets & 16) ? shade(c, effect, fade) : c);
        }
    } else if (dispcnt & DCNT_OBJ) {
        memset(objLeft, SCREEN_W, sizeof(objLeft));
        memset(objRight, 0, sizeof(objRight));
        memset(objects, 0xFF, sizeof(objects));
        render_sprites(-1, 0);
    }
    memset(line_edges, SCREEN_W, sizeof(line_edges));
    /* WIN0 优先于 WIN1，两者均优先于 OBJ 窗口。 */
    for (int win = 1; win >= 0; win--) {
        if (!(dispcnt & (1 << (13 + win)))) continue;
        u16 horizontal = io16(0x040 + win * 2), vertical = io16(0x044 + win * 2);
        u8 enable = io16(0x048) >> (win * 8);
        for (int y = 0; y < SCREEN_H; y++) {
            if (!in_range(y, vertical)) continue;
            u8 *edges = line_edges[y];
            if (win == 1 && win1_lines) horizontal = (u16)win1_lines[y];
            add_edge(edges, horizontal >> 8);
            add_edge(edges, horizontal & 255);
            for (unsigned x = 0, k = 0; x < SCREEN_W; x = edges[k++])
                if (in_range(x, horizontal)) memset(mask + y * SCREEN_W + x, enable, edges[k] - x);
        }
    }
    /* 关着的门也会打开 WINOBJ。仅在像素遮罩实际改变时需要逐像素合成。 */
    int water = bg2_alpha && !has_semi && !has_obj_window;
    int direct = mode <= 2 && !has_obj_window && (!blend || water);
    if (water) {
        memset(water_cache, 0, sizeof(water_cache));
        water_targets = control >> 8;
        water_a = clamp16(alpha & 31);
        water_b = clamp16((alpha >> 8) & 31);
    }
#ifdef AOS_PPU_TEST
    if (ppu_force_composite) direct = 0;
#endif
    if (direct && (water || (has_semi && (control & 0x3F00)))) {
        direct = 2;
    }
    /* 低四位标记模式、窗口、混色和明暗特效，bit4 表示存在半透明 OBJ。 */
    ppu_path_flags = (mode != 0) | (!!(dispcnt & 0xE000) << 1) |
                     (blend << 2) | (brightness << 3) | (has_semi << 4);
#ifdef AOS_STEREO
    int base_drawn = 0;
#endif
    if (direct) {
        for (int i = 0; i < 256; i++) {
            u16 c = ((const u16 *)gPalram)[i];
            bg_rgba[0][i] = rgb555(c);
            if (brightness) bg_rgba[1][i] = rgb555(shade(c, effect, fade));
        }
#ifdef AOS_STEREO
        /* 普通背景与水面按层合成双眼。半透明 OBJ 仍逐眼处理。 */
        paired = !right_eye && disparity[3] && !has_semi && (!water || !disparity[2]);
#endif
        if (water && draw_bg3_base(dispcnt)) {
            dispcnt &= ~DCNT_BG3;
#ifdef AOS_STEREO
            base_drawn = 1;
#endif
        } else {
            if (direct == 2) memset(bg_source, 0, sizeof(bg_source));
#ifdef AOS_STEREO
            if (paired && direct == 2) memset(right_source, 0, sizeof(right_source));
#endif
            for (int y = 0; y < SCREEN_H; ++y) {
                unsigned pos = y * SCREEN_W;
                for (unsigned k = 0; pos < (y + 1u) * SCREEN_W; ++k) {
                    u32 color = bg_rgba[(mask[pos] & 32) && (fade_targets & (1 << BACKDROP))][0];
                    unsigned end = y * SCREEN_W + line_edges[y][k];
                    while (pos < end) s_framebuffer[pos++] = color;
                }
            }
        }
#ifdef AOS_STEREO
        if (paired && !base_drawn && !(dispcnt & 0x6000) && mask[0] == 63 &&
            (io16(0x0E) & 3) == 3) {
            int depth = disparity[3];
            disparity[3] = paired = 0;
            if (water) render_text_bg(3, 2);
            else render_text_bg(3, 1);
            disparity[3] = depth;
            paired = base_drawn = 1;
            dispcnt &= ~DCNT_BG3;
        }
        if (paired && base_drawn) split_base(water);
        else if (paired) memcpy(right_frame, left_frame, sizeof(right_frame));
#endif
    } else {
        for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
            behind[i] = top[i] = (Pixel){backdrop, BACKDROP, 0};
    }
    PPU_MARK();
    for (int priority = 3; priority >= 0; priority--) {
        for (int bg = 3; bg >= 0; bg--) {
            if (!(dispcnt & (DCNT_BG0 << bg)) || (io16(8 + bg * 2) & 3) != priority) continue;
            if (mode == 0 || (mode == 1 && bg < 2)) {
#ifdef AOS_STEREO
                if (paired && disparity[bg]) {
                    right_eye = 1;
                    s_framebuffer = right_frame;
                    if (direct == 2) render_text_bg(bg, 2);
                    else render_text_bg(bg, 1);
                    right_eye = 0;
                    s_framebuffer = left_frame;
                }
#endif
                if (direct && water && bg == 2) {
                    render_text_bg(bg, 3);
                    direct = 1;
                } else if (direct == 2) render_text_bg(bg, 2);
                else if (direct) render_text_bg(bg, 1);
                else render_text_bg(bg, 0);
            } else if ((mode == 1 && bg == 2) || (mode == 2 && bg >= 2)) {
                if (direct == 2) render_affine_bg(bg, 2);
                else if (direct) render_affine_bg(bg, 1);
                else render_affine_bg(bg, 0);
            } else if (mode >= 3 && mode <= 5 && bg == 2) render_bitmap_bg(mode);
        }
        if (draw_objects) {
            render_sprites(priority, water && direct == 2);
        } else if (dispcnt & DCNT_OBJ) {
            for (int y = 0; y < SCREEN_H; ++y) {
                int end = y * SCREEN_W + objRight[priority][y];
                for (int i = y * SCREEN_W + objLeft[priority][y]; i < end; ++i)
                    if (objects[i].priority == priority) {
                        u16 color = ((const u16 *)gPalram)[256 + objects[i].index];
                        if (!direct) {
                            put(i, OBJ_LAYER, color, objects[i].semi);
                            continue;
                        }
                        if (!(mask[i] & (1 << OBJ_LAYER))) continue;
                        if (water && direct == 2) bg_source[i] = ((OBJ_LAYER + 1) << 8) | objects[i].index;
                        if (mask[i] & 32) {
                            int apply_fade = fade_targets & (1 << OBJ_LAYER);
                            if (direct == 2 && objects[i].semi) {
                                unsigned src = bg_source[i];
                                unsigned layer = src ? (src >> 8) - 1 : BACKDROP;
                                if (control & (256 << layer)) {
                                    u16 back = ((const u16 *)gPalram)[src & 255];
                                    color = mix555(color, back, clamp16(alpha & 31), clamp16((alpha >> 8) & 31));
                                    apply_fade = 0;
                                }
                            }
                            if (apply_fade) color = shade(color, effect, fade);
                        }
                        s_framebuffer[i] = rgb555(color);
#ifdef AOS_STEREO
                        if (paired) {
                            right_frame[i] = s_framebuffer[i];
                            if (water && direct == 2) right_source[i] = bg_source[i];
                        }
#endif
                    }
            }
        }
    }
    PPU_MARK();
    if (direct) return;
    int eva = clamp16(alpha & 31), evb = clamp16((alpha >> 8) & 31);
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

void ppu_render(void) {
#ifdef AOS_STEREO
    rendered_eighths = title_eighths ? title_eighths : disparity[3] * 8;
    paired = 0;
#endif
    render_eye();
#ifdef AOS_STEREO
    if (title_eighths || (disparity[3] && !paired)) {
        right_eye = 1;
        s_framebuffer = right_frame;
        render_eye();
        right_eye = 0;
        s_framebuffer = left_frame;
    }
#endif
}

u32 *ppu_get_framebuffer(void) {
    return s_framebuffer;
}
