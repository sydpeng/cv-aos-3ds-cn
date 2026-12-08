#ifndef PORT_FUNCTION_MAP_H
#define PORT_FUNCTION_MAP_H

#include "types.h"

/* 函数映射表条目：GBA ROM 函数地址 -> 原生 ARM 函数地址 */
struct FunctionMapEntry {
    u32 rom_addr;    /* GBA ROM 函数地址（bit0=0 的函数起始/内部点） */
    u32 native_addr; /* 原生函数地址（bit0=0，ARM 模式） */
};

/* 由 gen_function_map.py 生成（port/port_function_map.inc） */
extern const struct FunctionMapEntry gFunctionMap[];

#endif /* PORT_FUNCTION_MAP_H */
