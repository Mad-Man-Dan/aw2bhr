#include "global.h"

/* Promoted from assembly; each function below is byte-for-byte
 * identical to the original. Order is address order and must
 * stay that way -- the linker places this file's .text as one
 * contiguous block at 0x08037A78.
 * sub_08037A78 @ 0x08037A78
 */

struct Map37A78
{
    /* 0x0000 */ u16 unk00;
    /* 0x0002 */ u16 unk02;
    /* 0x0004 */ u8 filler_04[0x12 - 0x04];
    /* 0x0012 */ u8 unk12[0x417a - 0x12];
    /* 0x417a */ u16 unk417a[1];
};
/* The map pointer is stored in ROM and never changes. Reading it as const lets
 * the compiler load it once before each loop instead of on every pass. */
#define MAP (*(struct Map37A78 *const *)&gUnknown_08499590)

/* For every map cell that holds a unit, draws a small tile chosen by the
 * unit's army colour into the buffer a1, masking out what was there first. */
void sub_08037A78(int a1)
{
    int x;
    int y;

    for (y = 0; y < MAP->unk02; y++)
    {
        for (x = 0; x < MAP->unk00; x++)
        {
            u8 v = MAP->unk12[MAP->unk417a[y] + x];

            if (v != 0)
            {
                const u16 *src = (const u16 *)gUnknown_080A0F38 + gUnknown_08582E74[gUnknown_030040F8[(v >> 6) + 1] + 0x12];
                u16 *dst = (u16 *)a1 + gUnknown_03004010[x] + gUnknown_030032E0[y];

                dst[0] &= gUnknown_0849D534[0];
                dst[2] &= gUnknown_0849D534[1];
                dst[4] &= gUnknown_0849D534[2];
                dst[6] &= gUnknown_0849D534[3];
                dst[0] |= src[0];
                dst[2] |= src[2];
                dst[4] |= src[4];
                dst[6] |= src[6];
            }
        }
    }
}
