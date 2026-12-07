typedef unsigned char BYTE;
typedef long LONG;
typedef short SHORT;

extern LONG terrain_flags_5d45ac;
extern BYTE *mem_5d45c0;
extern BYTE *mem_5d45c4;
extern BYTE *object_base_9bcfd8;
extern BYTE *mem_9bcda4;
extern SHORT *object_index_9bcfc8;

extern void MemFree_526650(void *);
extern void TerrainSetup_4bd950(int);

void FreeTerrainResources(void)
{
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
