typedef unsigned char BYTE;
typedef short SHORT;
typedef long LONG;

extern LONG scan_count_6906d8;
extern LONG skip_count_6906dc;
extern LONG scan_metric_68c6d0;
extern BYTE cell_grid_68c6d8[];
extern SHORT scan_queue_690ae8[];
extern BYTE queue_tags_6906e0[];
extern BYTE recursion_guard_690ae0;

extern void QueueDrain_44df40(void);

union CellBytes {
    unsigned short w;
    struct { unsigned char x; unsigned char y; } b;
};

void ScanSeed(unsigned short packed, short radius, short tag)
{
    union CellBytes start;
    union CellBytes cell;
    union CellBytes work;
    int w;
    int rows;
    int cols;
    long q;
    unsigned int idx;

    w = 2 * radius + 1;
    cell.w = packed;
    start.b.x = cell.b.x - (BYTE)(radius + radius);
    start.b.y = cell.b.y - (BYTE)(radius + radius);
    cell.w = start.w;
    if (w == 0) goto tail;
    q = scan_count_6906d8;
    rows = w;
rowloop:
    cols = w;
inner:
    idx = ((cell.b.y & 0xfe) << 6) + (BYTE)(cell.b.x >> 1);
    scan_metric_68c6d0++;
    if (cell_grid_68c6d8[idx] == 0) {
        scan_queue_690ae8[q] = cell.w;
        queue_tags_6906e0[q] = (BYTE)tag;
        q++;
        work.w = cell.w;
        cell_grid_68c6d8[((work.b.y & 0xfe) << 6) + (BYTE)(work.b.x >> 1)] = 1;
    } else {
        skip_count_6906dc++;
    }
    scan_count_6906d8 = q;
    if (q == 0x400) {
        QueueDrain_44df40();
        q = scan_count_6906d8;
    }
    cell.b.x += 2;
    cols--;
    if (cols != 0) goto inner;
    rows--;
    cell.b.x = start.b.x;
    scan_count_6906d8 = q;
    cell.b.y += 2;
    if (rows != 0) goto rowloop;
tail:
    if (radius == 0x40) {
        QueueDrain_44df40();
        if (recursion_guard_690ae0 == 0) {
            recursion_guard_690ae0 = 1;
            ScanSeed(packed, radius, tag);
            recursion_guard_690ae0 = 0;
        }
    }
}
