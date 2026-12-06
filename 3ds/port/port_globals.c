#include "types.h"
#include "aos_memory.h"
#include "structs/main.h"
#include "structs/ewram.h"
#include "structs/entity_boxes.h"
#include "structs/render_slots.h"
#include "structs/agb_sram.h"
#include "agb_multi_sio_sync.h"

/*
 * GBA 构建里这些全局由 linker.ld 固定在 IWRAM/EWRAM 偏移上（或由 asm 定义）。
 * 原生 3DS 构建中在此统一定义。偏移精确性后续用链接脚本补齐。
 */

/* --- IWRAM 数据全局 --- */
struct DisplayRegisters gDisplayRegisters;
struct IwramData gIwramData;
u8 gIntrMainBuffer[0x880];
struct EntityBoxes gEntityBoxes[0xD0];

/* --- 精灵/OAM 系统 --- */
struct ObjAffine gObjAffine[0x20];
struct ObjState gObjState;
struct ObjEntry gObjEntries[0x100];
struct OamShadow gOamBuffer[0x100];
struct ObjLayer gObjLayers[0x20];

/* --- 文本 --- */
s32 gTextGlyphRows[12];

/* --- SIO 联机状态 --- */
struct MultiSioSyncState sMultiSioSyncState;
struct LinkFrameState sLinkFrameState;

/* --- 函数指针（由游戏 init 代码赋值，先置 NULL）--- */
s32 (*gObjAffineGetFlipXFunc)(s32);
s32 (*gObjAffineGetFlipYFunc)(s32);
u16 *(*gObjAllocManyFunc)(u32);
void (*gObjAddToLayerFunc)(u16 *, u32);
s32 (*gObjTilesGetTileFunc)(s32, s32, s32);
s32 (*gSpriteDrawAffineFunc)(struct EwramData_EntityData *entity);
s32 (*gSpriteDrawFunc)(struct EwramData_EntityData *entity);
void (*gObjAffineGetMatrixFunc)(struct Matrix2 *, s32);
void (*gMatrixMultiplyVec2Func)(s32 *, struct Matrix2 *, s32 *);
void (*gReadSramFast)(const void *src, void *dst, u32 size);
u32 (*gVerifySramFast)(const void *src, void *dst, u32 size);

/* --- ARM 机器码数组（原生构建暂空，后续替换为 C 函数指针）--- */
u8 gSpriteDrawArmCode[] = {0};
u8 gSpriteDrawAffineArmCode[] = {0};
u8 gObjBuildOamArm[] = {0};
