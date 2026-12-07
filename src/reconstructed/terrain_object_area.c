/*
 * Semantic reconstruction of UpdateTerrainObjectArea (PC RVA 0x000bdd40).
 *
 * NOT a certified implementation match. The isolated MSVC 4.2 probe has 186
 * instructions versus 186 in the reference and matches 101 normalized positions
 * with a 30-instruction prefix. See research/update-terrain-object-area.md.
 *
 * ScanFrame records the observed two-byte stack slots. Keeping the four unions
 * together makes the compiler reproduce cell=0x10, start=0x12, pos=0x14 and
 * mark=0x16, and allows the object loop to reuse the cell slot.
 */
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef short SHORT;
typedef long LONG;

#pragma pack(1)
typedef struct LandPos {
    unsigned long flags;
    short height;
    short unit_index;
    unsigned short unit_index_2;
    unsigned char cliff_index;
    unsigned char c_2;
    unsigned char c_3;
    unsigned char brightness;
    unsigned char unit_shadow;
    unsigned char ph_2;
} LandPos;
#pragma pack()

extern LandPos level_data[];
extern short light_x;
extern short light_y;
extern short light_z;
extern BYTE terrain_mode_5d45a8;
extern SHORT *object_index_9bcfc8;
extern BYTE *object_base_9bcfd8;
extern LONG object_base_offset_5d45b0;
/* The reference tests all four bytes with ebp = 4, not a byte immediate. */
extern LONG terrain_flag_895da8;
extern BYTE occupancy_9bc318[];
extern void TerrainFlush_4206d0(void);

union CellBytes {
    unsigned short w;
    struct { unsigned char x; unsigned char y; } b;
};

typedef struct ScanFrame {
    union CellBytes cell;
    union CellBytes start;
    union CellBytes pos;
    union CellBytes mark;
} ScanFrame;

#define cell_index(w) (((w) & 0xfe) << 1 | ((w) & 0xfe00))
#define cell_ptr(w) ((LandPos *)((long *)level_data + cell_index(w)))

void TerrainObjectUpdateA(union CellBytes packed, long offset);
void TerrainObjectUpdateB(union CellBytes packed, long offset);

void UpdateTerrainObjectArea(unsigned short center, short radius)
{
    ScanFrame frame;
    LandPos *tile;
    short center_height;
    short east_height;
    short south_height;
    int eastdiff;
    int southdiff;
    int value;
    int side;
    int rows;
    int cols;
    int x;
    unsigned char y;
    int object;
    long offset;
    unsigned char width;

    if (terrain_mode_5d45a8 != 3)
        return;
    side = radius * 2 + 1;
    frame.start.w = center;
    width = (unsigned char)radius;
    width += width;
    frame.start.b.x -= width;
    frame.start.b.y -= width;
    frame.pos.w = frame.start.w;
    rows = side;
    if (side != 0) {
        while (rows != 0) {
            cols = side;
            if (cols != 0) {
                do {
                    frame.cell.w = frame.pos.w;
                    tile = cell_ptr(frame.cell.w);
                    center_height = tile->height;
                    frame.mark = frame.cell;
                    frame.mark.b.x += 2;
                    east_height = (short)((short *)cell_ptr(frame.mark.w))[2];
                    eastdiff = center_height - east_height;
                    frame.mark.b.y += 2;
                    frame.mark.b.x -= 2;
                    south_height = (short)((short *)cell_ptr(frame.mark.w))[2];
                    southdiff = south_height - center_height;
                    value = (light_z + light_y * southdiff - light_x * eastdiff) / 350;
                    value += ((tile->unit_shadow & 0xf) + 8) << 4;
                    if (value < 0) {
                        value = 0;
                    } else if (value >= 0x100) {
                        value = 0xff;
                    }
                    tile->brightness = (unsigned char)value;
                    cols--;
                    frame.pos.b.x += 2;
                } while (cols != 0);
            }
            rows--;
            frame.pos.b.y += 2;
            frame.pos.b.x = frame.start.b.x;
        }
    }

    frame.start.w = center;
    width = (unsigned char)radius;
    width += width;
    frame.start.b.x -= width;
    frame.start.b.y -= width;
    frame.pos.w = frame.start.w;
    rows = side;
    if (side != 0) {
        while (rows != 0) {
            cols = side;
            if (cols != 0) {
                do {
                    if (terrain_mode_5d45a8 == 3) {
                        frame.cell.w = frame.pos.w;
                        x = frame.cell.b.x >> 1;
                        y = frame.cell.b.y >> 1;
                        object = object_index_9bcfc8[y * 128 + x];
                        if (object >= 0) {
                            object_base_9bcfd8[object * 8 + 2] &= ~2;
                            object_base_9bcfd8[object * 8 + 3]++;
                        }
                        offset = object_base_offset_5d45b0
                            + ((x & ~0x1f) << 11)
                            + ((y & ~0x1f) << 13)
                            + ((x & 0x1f) << 3)
                            + ((y & 0x1f) << 11);
                        if ((terrain_flag_895da8 & 4) != 0) {
                            TerrainObjectUpdateA(frame.cell, offset);
                        } else {
                            TerrainObjectUpdateB(frame.cell, offset);
                        }
                        occupancy_9bc318[(x >> 2) + (y & ~3) * 8] = 1;
                    }
                    frame.pos.b.x += 2;
                    cols--;
                } while (cols != 0);
            }
            rows--;
            frame.pos.b.y += 2;
            frame.pos.b.x = frame.start.b.x;
        }
    }
    TerrainFlush_4206d0();
}
