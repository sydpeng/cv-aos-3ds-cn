#include "types.h"
#include "syscalls.h"
#include "agb_print.h"
#include <string.h>
#include <math.h>

/*
 * GBA BIOS SWI 函数的原生 C 实现（HLE）。
 * 原版由 asm/libagbsyscall.s 通过 svc 指令调用 BIOS。
 * IntrWait / VBlankIntrWait / SoftReset 依赖中断与游戏循环基础设施，暂为 no-op，
 * 待 3DS 主循环搭建后再接。
 */

/* SWI 0x0B —— 内存拷贝/填充 */
void CpuSet(const void *src, void *dest, u32 control) {
    u32 count = control & 0x1FFFFF;
    if (count == 0) count = 0x10000; /* CpuSet 计数值 0 表示 0x10000 */
    u32 isFill = (control >> 24) & 1;
    u32 is32bit = (control >> 26) & 1;
    if (is32bit) {
        u32 *d = (u32 *)dest;
        const u32 *s = (const u32 *)src;
        if (isFill) {
            u32 v = s[0];
            for (u32 i = 0; i < count; i++) d[i] = v;
        } else {
            for (u32 i = 0; i < count; i++) d[i] = s[i];
        }
    } else {
        u16 *d = (u16 *)dest;
        const u16 *s = (const u16 *)src;
        if (isFill) {
            u16 v = s[0];
            for (u32 i = 0; i < count; i++) d[i] = v;
        } else {
            for (u32 i = 0; i < count; i++) d[i] = s[i];
        }
    }
}

/* SWI 0x06 —— 有符号除法（商） */
s32 Div(s32 num, s32 denom) {
    if (denom == 0) return (num < 0) ? -1 : 0;
    return num / denom;
}

/* SWI 0x06 —— 有符号除法（余数） */
s32 Mod(s32 num, s32 denom) {
    if (denom == 0) return num;
    return num % denom;
}

/* SWI 0x08 —— 整数平方根 */
u16 Sqrt(u32 num) {
    u32 root = 0;
    u32 bit = 1u << 30;
    while (bit > num) bit >>= 2;
    while (bit != 0) {
        if (num >= root + bit) {
            num -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
        bit >>= 2;
    }
    return (u16)root;
}

/* SWI 0x0A —— 反正切（返回 0..0xFFFF 映射到 0..2π） */
u16 ArcTan2(s16 x, s16 y) {
    double angle = atan2((double)y, (double)x);
    if (angle < 0) angle += 2.0 * M_PI;
    return (u16)(angle / (2.0 * M_PI) * 65536.0);
}

/* SWI 0x0E —— 背景仿射矩阵计算 */
void BgAffineSet(struct BgAffineSrcData *src, struct BgAffineDstData *dest, s32 count) {
    for (s32 i = 0; i < count; i++) {
        struct BgAffineSrcData *s = &src[i];
        struct BgAffineDstData *d = &dest[i];
        /* sx/sy 为 1.8 定点；alpha 0..0xFFFF = 0..2π */
        float fx = s->sx / 256.0f;
        float fy = s->sy / 256.0f;
        float ang = s->alpha / 65536.0f * 2.0f * (float)M_PI;
        float c = cosf(ang);
        float sn = sinf(ang);
        float pa = fx * c;
        float pb = -fy * sn;
        float pc = fx * sn;
        float pd = fy * c;
        d->pa = (s16)(pa * 256.0f);
        d->pb = (s16)(pb * 256.0f);
        d->pc = (s16)(pc * 256.0f);
        d->pd = (s16)(pd * 256.0f);
        d->dx = (s32)(s->scrX - (s->texX * pa + s->texY * pc));
        d->dy = (s32)(s->scrY - (s->texX * pb + s->texY * pd));
    }
}

/* SWI 0x11 —— GBA LZ77 解压 */
void LZ77UnCompWram(const u32 *src, void *dest) {
    const u8 *in = (const u8 *)src;
    u8 *out = (u8 *)dest;
    u32 header = in[0] | (in[1] << 8) | (in[2] << 16) | (in[3] << 24);
    in += 4;
    /* 解压后大小在字节 1-3（24 位小端） */
    u32 outLen = (header >> 8) & 0xFFFFFF;
    u32 outCount = 0;

    while (outCount < outLen) {
        u8 flags = *in++;
        for (int i = 0; i < 8 && outCount < outLen; i++) {
            if (flags & 0x80) {
                u16 token = in[0] | (in[1] << 8);
                in += 2;
                u32 length = ((token >> 12) & 0xF) + 3; /* 4 位长度字段，+3 */
                u32 disp = token & 0xFFF;
                const u8 *ref = out - disp - 1;
                for (u32 j = 0; j < length && outCount < outLen; j++) {
                    *out++ = *ref++;
                    outCount++;
                }
            } else {
                *out++ = *in++;
                outCount++;
            }
            flags <<= 1;
        }
    }
}

/* SWI 0x04 —— 等待中断（暂 no-op，待主循环接上） */
void IntrWait(s32 flagClear, s32 interruptFlags) {
    (void)flagClear;
    (void)interruptFlags;
}

/* SWI 0x00 —— 软复位（暂 no-op） */
void SoftReset(u32 resetFlags) {
    (void)resetFlags;
}

/* 断言（原 agb_print.c 提供；暂 no-op） */
void AGBAssert(const char *pFile, int nLine, const char *pExpression, int nStopProgram) {
    (void)pFile;
    (void)nLine;
    (void)pExpression;
    (void)nStopProgram;
}
