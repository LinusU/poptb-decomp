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
extern short light_x[];

union CellBytes {
    unsigned short w;
    struct { unsigned char x; unsigned char y; } b;
};

#define cell_index(w) (((w) & 0xfe) << 1 | ((w) & 0xfe00))
#define cell_ptr(w) ((LandPos *)((long *)level_data + cell_index(w)))

void UpdateTerrainBrightness(unsigned short packed)
{
    union CellBytes cell;
    union CellBytes mark;
    LandPos *tile;
    short center;
    short east;
    short south;
    int value;
    int eastdiff;
    int southdiff;

    cell.w = packed;
    tile = cell_ptr(cell.w);
    center = tile->height;
    mark = cell;
    mark.b.x += 2;
    east = cell_ptr(mark.w)->height;
    eastdiff = center - east;
    mark.b.x -= 2;
    mark.b.y += 2;
    south = cell_ptr(mark.w)->height;
    southdiff = south - center;
    value = (light_x[2] + light_x[1] * southdiff - light_x[0] * eastdiff) / 350;
    value += ((tile->unit_shadow & 0xf) + 8) << 4;
    if (value < 0)
        value = 0;
    else if (value >= 0x100)
        value = 0xff;
    tile->brightness = (unsigned char)value;
}
