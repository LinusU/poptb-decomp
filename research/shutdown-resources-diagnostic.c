typedef unsigned char BYTE;
typedef long LONG;

extern LONG terrain_flags_5d45ac;
extern long *predptr;
void pred1(void){ *predptr &= -5; }
void pred2(void){ long *p = &terrain_flags_5d45ac; *p &= -5; }

extern BYTE shutdown_flag_5d45a8;
extern LONG terrain_flags_5d45ac;
extern BYTE *entity_table_9bcd90;
extern BYTE *entity_recs_9bcfd4;
extern BYTE *mem_5d45bc;

extern void ResourceInit(int);
extern void LightingResources_4bd700(int);
extern void TerrainResources(int);
extern void MemFree_526650(void *);

void ShutdownTerrainResources(void)
{
    shutdown_flag_5d45a8 = 1;
    ResourceInit(0);
    if ((terrain_flags_5d45ac & 0x4) != 0) {
        MemFree_526650(entity_table_9bcd90);
        MemFree_526650(entity_recs_9bcfd4);
        terrain_flags_5d45ac &= ~0x4;
    }
    LightingResources_4bd700(0);
    TerrainResources(0);
    if ((terrain_flags_5d45ac & 0x100) != 0) {
        MemFree_526650(mem_5d45bc);
        terrain_flags_5d45ac &= ~0x100;
    }
}
