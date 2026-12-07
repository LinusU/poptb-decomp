typedef unsigned char BYTE;
typedef long LONG;
typedef short SHORT;

extern LONG terrain_flags_5d45ac;
extern BYTE *mem_5d45c0;
extern BYTE *mem_5d45c4;
extern BYTE *object_base_9bcfd8;
extern BYTE *mem_9bcda4;
extern SHORT *object_index_9bcfc8;

extern void *MemAlloc_526630(long);
extern void MemFree_526650(void *);
extern void Close_4a3200(void);
extern void Free_4a3d20(void);
extern long Open_5001b0(const char *, void *);
extern long Read_525f80(const char *, void *, long, void *);
extern void TerrainSetup_4bd950(int);

void TerrainResources(int mode)
{
    int local;

    if (mode != 0) {
        if ((terrain_flags_5d45ac & 0x10) == 0) {
            mem_5d45c0 = (BYTE *)MemAlloc_526630(0x20000);
            Close_4a3200();
            Free_4a3d20();
            Open_5001b0((const char *)0x89cd23, (void *)0x5d4664);
            Read_525f80((const char *)0x89cd23, mem_5d45c0, 0x20000, &local);
            mem_5d45c4 = (BYTE *)MemAlloc_526630(0x10000);
            object_base_9bcfd8 = (BYTE *)MemAlloc_526630(0x1000);
            mem_9bcda4 = (BYTE *)MemAlloc_526630(0x400);
            object_index_9bcfc8 = (SHORT *)MemAlloc_526630(0x8000);
            terrain_flags_5d45ac |= 0x10;
        }
        TerrainSetup_4bd950(1);
    } else {
        if ((terrain_flags_5d45ac & 0x10) != 0) {
            MemFree_526650(mem_5d45c0);
            MemFree_526650(mem_5d45c4);
            MemFree_526650(object_base_9bcfd8);
            MemFree_526650(mem_9bcda4);
            MemFree_526650(object_index_9bcfc8);
            terrain_flags_5d45ac &= ~0x10;
        }
        TerrainSetup_4bd950(0);
    }
}
