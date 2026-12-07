typedef unsigned char BYTE;
typedef long LONG;

extern LONG terrain_flags_5d45ac;
extern BYTE *table_5d45c8;
extern BYTE *table_5d45cc;
extern BYTE *table_5d45d0;
extern LONG shade_state_5d45d8;

extern void ResourceClose_4a3200(void);
extern void ResourceFree_4a3d20(void);
extern void ResourceOpen_5001b0(void *resource, void *name);
extern void ResourceRead_525f80(void *resource, BYTE *dst, long size, void *outread);
extern void GenerateFadeRamps(void);
extern void UpdateShadeTable(void);

void LoadTerrainLighting(void)
{
    int outread;

    if ((terrain_flags_5d45ac & 8) != 0) {
        ResourceClose_4a3200();
        ResourceFree_4a3d20();
        ResourceOpen_5001b0((void *)0x89cd23, (void *)0x892853);
        ResourceRead_525f80((void *)0x89cd23, table_5d45c8, 0x48000, &outread);
        ResourceClose_4a3200();
        ResourceFree_4a3d20();
        ResourceOpen_5001b0((void *)0x89cd23, (void *)0x892873);
        ResourceRead_525f80((void *)0x89cd23, table_5d45cc, 0x2000, &outread);
        ResourceClose_4a3200();
        ResourceFree_4a3d20();
        ResourceOpen_5001b0((void *)0x89cd23, (void *)0x892893);
        ResourceRead_525f80((void *)0x89cd23, table_5d45d0, 0x10000, &outread);
        GenerateFadeRamps();
    }
    if ((terrain_flags_5d45ac & 0x10) != 0) {
        shade_state_5d45d8 = 1;
        UpdateShadeTable();
    }
}
