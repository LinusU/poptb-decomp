typedef unsigned char BYTE;
typedef short SHORT;
typedef long LONG;

extern BYTE terrain_mode_5d45a8;
extern LONG terrain_flags_5d45ac;
extern BYTE display_mode_895da4[4];
extern BYTE *entity_table_9bcd90;
extern BYTE *entity_recs_9bcfd4;
extern LONG entity_count_9bcfd0;
extern BYTE *mem_5d45bc;
extern BYTE path_table_89cd20[];
extern BYTE strings_5d45f0[];

extern void ResourceInit(int);
extern void LightingResources_4bd700(int);
extern void TerrainResources(int);
extern void *MemAlloc_526630(long);
extern void MemFree_526650(void *);
extern void Close_4a3200(void);
extern void Free_4a3d20(void);
extern long Open_5001b0(const void *, void *);
extern long Read_525f80(const void *, void *, long, void *);
extern void LoadTerrainLighting_4bda70(void);
extern void UpdateTerrainBrightness(unsigned short);
extern void UpdateTerrainObject(unsigned short);
extern void fn_4206d0(void);
extern void fn_42b1b0(void);
extern void fn_42af10(void);

union CellBytes {
    unsigned short w;
    struct { unsigned char x; unsigned char y; } b;
};

void InitTerrain(void)
{
    LONG out;
    BYTE *p;
    LONG n;
    LONG m;
    BYTE *q;
    LONG neg;
    SHORT z;
    union CellBytes scan;
    union CellBytes rowstart;
    LONG rows;
    LONG cols;
    int inc;

    terrain_mode_5d45a8 = 3;
    ResourceInit(0);
    if ((display_mode_895da4[2] & 1) == 0) {
        if ((terrain_flags_5d45ac & 4) == 0) {
            entity_table_9bcd90 = (BYTE *)MemAlloc_526630(0x80000);
            entity_recs_9bcfd4 = (BYTE *)MemAlloc_526630(0x28000);
            terrain_flags_5d45ac |= 4;
        }
        p = entity_table_9bcd90;
        n = 0x10000;
        neg = -1;
        do {
            *(LONG *)(p + 4) = neg;
            p += 8;
            n--;
        } while (n != 0);
        q = entity_recs_9bcfd4;
        m = 0x4000;
        z = 0;
        do {
            *(LONG *)q = neg;
            q += 0xa;
            m--;
            *(LONG *)(q - 6) = neg;
            *(SHORT *)(q - 2) = z;
        } while (m != 0);
        entity_count_9bcfd0 = 0;
    } else {
        if ((terrain_flags_5d45ac & 4) != 0) {
            MemFree_526650(entity_table_9bcd90);
            MemFree_526650(entity_recs_9bcfd4);
            terrain_flags_5d45ac &= ~4;
        }
    }
    LightingResources_4bd700(1);
    TerrainResources(1);
    if ((terrain_flags_5d45ac & 0x100) == 0) {
        mem_5d45bc = (BYTE *)MemAlloc_526630(0x10000);
        Close_4a3200();
        Free_4a3d20();
        Open_5001b0(path_table_89cd20 + 3, strings_5d45f0 + 0x2c);
        Read_525f80(path_table_89cd20 + 3, mem_5d45bc, 0x10000, &out);
        terrain_flags_5d45ac |= 0x100;
    }
    LoadTerrainLighting_4bda70();
    if (terrain_mode_5d45a8 == 3) {
        inc = 0x80;
        rows = 0x81;
        scan.w = 0;
        inc = 0x2;
        do {
            scan.b.x += 0x80;
            scan.b.y += 0x80;
            rowstart.w = scan.w;
            cols = 0x81;
            do {
                UpdateTerrainBrightness(rowstart.w);
                rowstart.b.x += 2;
                cols--;
            } while (cols != 0);
            rows--;
            scan.b.y += 2;
        } while (rows != 0);
        rows = 0x81;
        scan.w = 0;
        do {
            scan.b.x += 0x80;
            scan.b.y += 0x80;
            rowstart.w = scan.w;
            cols = 0x81;
            do {
                UpdateTerrainObject(rowstart.w);
                rowstart.b.x += 2;
                cols--;
            } while (cols != 0);
            rows--;
            scan.b.y += 2;
        } while (rows != 0);
        fn_4206d0();
    }
    fn_42b1b0();
    fn_42af10();
}
