typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef short SHORT;
typedef long LONG;

extern BYTE terrain_mode_5d45a8;
extern SHORT *object_index_9bcfc8;
extern BYTE *object_base_9bcfd8;
extern LONG object_base_offset_5d45b0;
extern BYTE terrain_flag_895da8;
extern BYTE occupancy_9bc318[];

void TerrainObjectUpdateA(unsigned short packed, long offset);
void TerrainObjectUpdateB(unsigned short packed, long offset);

union CellBytes {
    unsigned short w;
    struct { unsigned char x; unsigned char y; } b;
};

void UpdateTerrainObject(unsigned short packed)
{
    union CellBytes cell;
    int x;
    int y;
    int object;
    long offset;

    if (terrain_mode_5d45a8 != 3)
        return;
    cell.w = packed;
    x = cell.b.x >> 1;
    y = cell.b.y >> 1;
    object = object_index_9bcfc8[y * 128 + x];
    if (object >= 0) {
        object_base_9bcfd8[object * 8 + 2] &= ~2;
        object_base_9bcfd8[object * 8 + 3]++;
    }
    offset = ((x & ~31) << 11) + ((y & ~31) << 13) + ((x & 31) * 8) + ((y & 31) << 11) + object_base_offset_5d45b0;
    if (terrain_flag_895da8 & 4)
        TerrainObjectUpdateA(cell.w, offset);
    else
        TerrainObjectUpdateB(cell.w, offset);
    occupancy_9bc318[(x >> 2) + (y & ~3) * 8] = 1;
}
