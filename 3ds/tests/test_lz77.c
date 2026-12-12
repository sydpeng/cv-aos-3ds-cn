#include "syscalls.h"
#include <string.h>

int main(void) {
    /* ABC + six bytes at distance three + ! */
    static const union { u32 align; u8 bytes[11]; } input = {
        .bytes = {0x10, 10, 0, 0, 0x10, 'A', 'B', 'C', 0x30, 2, '!'}
    };
    u8 buffer[1024] = {0};
    LZ77UnCompWram(&input.align, buffer + 768);
    struct BgAffineSrcData src = {0x8000, 0x8000, 120, 80, 256, 256, 0};
    struct BgAffineDstData dst;
    BgAffineSet(&src, &dst, 1);
    if (dst.dx != 8 * 256 || dst.dy != 48 * 256) return 1;
    return memcmp(buffer + 768, "ABCABCABC!", 11) != 0;
}
