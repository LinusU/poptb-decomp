typedef unsigned char BYTE;
typedef long LONG;

extern BYTE shutdown_flag_5d45a8;
extern LONG terrain_flags_5d45ac;
extern BYTE *entity_table_9bcd90;
extern BYTE *entity_recs_9bcfd4;
extern BYTE *mem_5d45bc;
extern BYTE path_table_89cd20[];
extern BYTE strings_5d45f0[];

extern void LightingResources_4bd700(int);
extern void TerrainResources(int);
extern void ResourceInit(int);
extern void *MemAlloc_526630(long);
extern void MemFree_526650(void *);
extern void Close_4a3200(void);
extern void Free_4a3d20(void);
extern long Open_5001b0(const void *, void *);
extern long Read_525f80(const void *, void *, long, void *);
extern void fn_42af10(void);

extern long *predptr;
void rpred1(void){ *predptr &= -5; }
void rpred2(void){ long *p = &terrain_flags_5d45ac; *p &= -5; }

void ReloadTerrain(void)
{
    LONG out;

    shutdown_flag_5d45a8 = 2;
    if ((terrain_flags_5d45ac & 4) != 0) {
        MemFree_526650(entity_table_9bcd90);
        MemFree_526650(entity_recs_9bcfd4);
        terrain_flags_5d45ac &= ~4;
    }
    LightingResources_4bd700(1);
    TerrainResources(0);
    ResourceInit(1);
    if ((terrain_flags_5d45ac & 0x100) == 0) {
        mem_5d45bc = (BYTE *)MemAlloc_526630(0x10000);
        Close_4a3200();
        Free_4a3d20();
        Open_5001b0(path_table_89cd20 + 3, strings_5d45f0 - 0x14);
        Read_525f80(path_table_89cd20 + 3, mem_5d45bc, 0x10000, &out);
        terrain_flags_5d45ac |= 0x100;
    }
    fn_42af10();
}
