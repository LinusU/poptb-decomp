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

union CellBytes {
    unsigned short w;
    struct { unsigned char x; unsigned char y; } b;
};

#define cell_index(w) (((w) & 0xfe) << 1 | ((w) & 0xfe00))
#define cell_ptr(w) ((LandPos *)((long *)level_data + cell_index(w)))

void UpdateTerrainBrightnessArea(unsigned short center, short radius)
{
    union CellBytes start;
    union CellBytes pos;
    union CellBytes mark;
    union CellBytes cell;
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
    unsigned char width;

    side = radius * 2 + 1;
    start.w = center;
    width = (unsigned char)radius;
    width += width;
    start.b.x -= width;
    start.b.y -= width;
    pos.w = start.w;
    rows = side;
    if (side != 0) {
        while (rows != 0) {
            cols = side;
            while (cols != 0) {
                cell.w = pos.w;
                tile = cell_ptr(cell.w);
                center_height = tile->height;
                mark = cell;
                mark.b.x += 2;
                east_height = cell_ptr(mark.w)->height;
                eastdiff = center_height - east_height;
                mark.b.x -= 2;
                mark.b.y += 2;
                south_height = cell_ptr(mark.w)->height;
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
                pos.b.x += 2;
            }
            rows--;
            pos.b.y += 2;
            pos.b.x = start.b.x;
        }
    }
}

void UpdateTerrainBrightness(unsigned short packed)
{
    union CellBytes cell;
    LandPos *tile;
    short center;
    short east;
    short south;
    int value;
    int eastdiff;
    int southdiff;

    tile = cell_ptr(packed);
    center = tile->height;
    cell.w = packed;
    cell.b.x += 2;
    east = cell_ptr(cell.w)->height;
    eastdiff = center - east;
    cell.b.x -= 2;
    cell.b.y += 2;
    south = cell_ptr(cell.w)->height;
    southdiff = south - center;
    value = (light_z + light_y * southdiff - light_x * eastdiff) / 350;
    value += ((tile->unit_shadow & 0xf) + 8) << 4;
    if (value < 0)
        value = 0;
    else if (value >= 0x100)
        value = 0xff;
    tile->brightness = (unsigned char)value;
}
