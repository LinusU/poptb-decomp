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

void ScanSeed(SHORT center, SHORT radius, SHORT tag)
{
    BYTE u0, v0, u, v;
    SHORT w;
    LONG rows;
    LONG cols;
    LONG q;
    BYTE cellu, cellv;

    w = 2 * radius + 1;
    u0 = (BYTE)(center & 0xff) - (BYTE)(radius + radius);
    v0 = (BYTE)(center >> 8) - (BYTE)(radius + radius);
    u = u0;
    v = v0;
    if (w == 0) goto tail;
    q = scan_count_6906d8;
    rows = w;
rowloop:
    cols = w;
    cellv = v & 0xfe;
    cellv <<= 6;
inner:
    cellu = u >> 1;
    scan_metric_68c6d0++;
    if (cell_grid_68c6d8[(BYTE)cellu + cellv] == 0) {
        SHORT uv = (SHORT)((v << 8) | u);
        scan_queue_690ae8[q] = uv;
        queue_tags_6906e0[q] = (BYTE)tag;
        q++;
        cell_grid_68c6d8[((v & 0xfe) << 6) + (BYTE)(u >> 1)] = 1;
    } else {
        skip_count_6906dc++;
    }
    scan_count_6906d8 = q;
    if (q == 0x400) {
        QueueDrain_44df40();
        q = scan_count_6906d8;
    }
    u += 2;
    cols--;
    if (cols != 0) goto inner;
    rows--;
    u = u0;
    scan_count_6906d8 = q;
    v += 2;
    if (rows != 0) goto rowloop;
tail:
    if (radius == 0x40) {
        QueueDrain_44df40();
        if (recursion_guard_690ae0 == 0) {
            recursion_guard_690ae0 = 1;
            ScanSeed(center, radius, tag);
            recursion_guard_690ae0 = 0;
        }
    }
}
