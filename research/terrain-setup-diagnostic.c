typedef unsigned char BYTE;
typedef long LONG;
typedef short SHORT;

extern LONG terrain_flags_5d45ac;
extern BYTE *mem_5d45b4;
extern BYTE display_mode_895da4[];
extern BYTE *object_base_9bcfd8;
extern SHORT *object_index_9bcfc8;
extern LONG object_free_9bcfc0;
extern LONG object_tail_9bcfbc;

extern void *MemAlloc_526630(long);
extern void MemFree_526650(void *);

void TerrainSetup_4bd950(int mode)
{
    int i;
    BYTE *rec;

    if (mode != 0) {
        if ((terrain_flags_5d45ac & 0x20) != 0) {
            LONG depth = terrain_flags_5d45ac & 0x40;
            if (depth != 0 && (display_mode_895da4[3] & 0x80) != 0)
                return;
            if (depth == 0 && (display_mode_895da4[3] & 0x80) == 0)
                return;
            TerrainSetup_4bd950(0);
        }
        if ((display_mode_895da4[3] & 0x80) != 0) {
            mem_5d45b4 = (BYTE *)MemAlloc_526630(0x80000);
            terrain_flags_5d45ac |= 0x40;
        } else {
            mem_5d45b4 = (BYTE *)MemAlloc_526630(0x20000);
            terrain_flags_5d45ac &= ~0x40;
        }
        rec = object_base_9bcfd8;
        for (i = 0; i < 0x200; i++, rec += 8) {
            rec[0] = 0;
            rec[1] = 0;
            rec[2] = 0;
            rec[3] = 0;
            *(SHORT *)(rec + 4) = (SHORT)(i + 1);
            *(SHORT *)(rec + 6) = (SHORT)(i - 1);
        }
        *(SHORT *)(object_base_9bcfd8 + 6) = -1;
        *(SHORT *)(object_base_9bcfd8 + 0xffc) = -1;
        object_free_9bcfc0 = 0;
        object_tail_9bcfbc = 0x1ff;
        memset(object_index_9bcfc8, 0xff, 0x8000);
        terrain_flags_5d45ac |= 0x20;
    } else {
        if ((terrain_flags_5d45ac & 0x20) != 0) {
            MemFree_526650(mem_5d45b4);
            terrain_flags_5d45ac &= ~0x20;
        }
    }
}
