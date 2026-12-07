typedef unsigned char BYTE;
typedef long LONG;
typedef short SHORT;

extern LONG terrain_flags_5d45ac;
extern BYTE *mem_5d45b0;
extern BYTE *mem_5d45b8;
extern BYTE *table_5d45c8;
extern BYTE *table_5d45cc;
extern BYTE *table_5d45d0;

extern void *MemAlloc_526630(long);
extern void MemFree_526650(void *);

void LightingResources(int mode)
{
    int off;
    short v;

    if (mode != 0) {
        if ((terrain_flags_5d45ac & 0x8) == 0) {
            mem_5d45b0 = (BYTE *)MemAlloc_526630(0x100000);
            table_5d45c8 = (BYTE *)MemAlloc_526630(0x48000);
            table_5d45cc = (BYTE *)MemAlloc_526630(0x2000);
            table_5d45d0 = (BYTE *)MemAlloc_526630(0x10000);
            mem_5d45b8 = (BYTE *)MemAlloc_526630(0x900);
            off = 0x8fe;
            for (v = 0xd3d; off >= 0; off -= 2, v -= 3) {
                if (off < 0x100)
                    *(SHORT *)((BYTE *)mem_5d45b8 + off) = 0x140;
                else if (off > 0x2d4)
                    *(SHORT *)((BYTE *)mem_5d45b8 + off) = 0x400;
                else
                    *(SHORT *)((BYTE *)mem_5d45b8 + off) = v;
            }
            terrain_flags_5d45ac |= 0x8;
        }
    } else {
        if ((terrain_flags_5d45ac & 0x8) != 0) {
            MemFree_526650(mem_5d45b0);
            MemFree_526650(table_5d45c8);
            MemFree_526650(table_5d45cc);
            MemFree_526650(table_5d45d0);
            MemFree_526650(mem_5d45b8);
            terrain_flags_5d45ac &= ~0x8;
        }
    }
}
