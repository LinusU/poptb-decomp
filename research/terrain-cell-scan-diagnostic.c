typedef unsigned char BYTE;
typedef unsigned short WORD;
extern BYTE occupancy_grid[128][128];
extern unsigned short scan_queue[1024];
extern unsigned char scan_flags[1024];
extern long scan_count;
extern long scan_conflicts;
extern long occupancy_tests;
extern unsigned char scan_recursion_guard;
void DrainTerrainCellScan(void);
union CellBytes { unsigned short w; struct { unsigned char x; unsigned char y; } b; };
void TerrainCellScan(unsigned short center, short radius, unsigned char flags)
{
    union CellBytes start;
    union CellBytes pos;
    union CellBytes mark;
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
            occupancy_tests++;
            if (occupancy_grid[pos.b.y >> 1][pos.b.x >> 1] == 0) {
                scan_queue[scan_count] = pos.w;
                scan_flags[scan_count] = flags;
                mark.w = pos.w;
                scan_count++;
                occupancy_grid[mark.b.y >> 1][mark.b.x >> 1] = 1;
            } else {
                scan_conflicts++;
            }
            if (scan_count == 0x400) {
                DrainTerrainCellScan();
            }
            cols--;
            pos.b.x += 2;
        }
        rows--;
        pos.b.x = start.b.x;
        pos.b.y += 2;
    }
    }
    if (radius == 0x40) {
        DrainTerrainCellScan();
        if (scan_recursion_guard == 0) {
            scan_recursion_guard = 1;
            TerrainCellScan(center, radius, flags);
            scan_recursion_guard = 0;
        }
    }
}

BYTE terrainpad[0x28a6d0] = { 1 };
long occupancy_tests = 1;
BYTE terrainpad1[4] = { 1 };
BYTE occupancy_grid[128][128] = { { 1 } };
long scan_count = 1;
long scan_conflicts = 1;
unsigned char scan_flags[1024] = { 1 };
unsigned char scan_recursion_guard = 1;
unsigned short scan_queue[1024] = { 1 };

void DrainTerrainCellScan(void)
{
}
