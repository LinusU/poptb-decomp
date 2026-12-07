/*
 * Semantic reconstruction of SampleTerrainHeight (PC RVA 0x0004e940).
 *
 * NOT a certified implementation match: the pinned MSVC 4.2 probe matches
 * 145 of 168 normalized instruction positions. See research/sample-terrain-height.md.
 * Keep the source spelling/type forms stable unless a probe explains a change;
 * MSVC 4.2 register allocation is sensitive to whole-translation-unit state.
 */
typedef struct LandPos {
    unsigned long flags;
    short height;
    unsigned short unit_index;
    unsigned short unit_index_2;
    unsigned char cliff_index;
    unsigned char c_2;
    unsigned char c_3;
    unsigned char brightness;
    unsigned char unit_shadow;
    unsigned char ph_2;
} LandPos;

extern LandPos level_data[16384];

union CellBytes {
    unsigned short w;
    struct { unsigned char x; unsigned char y; } b;
};

#define cell_index(w) (((w) & 0xfe) << 1 | ((w) & 0xfe00))
#define cell_height(w) (*(short *)((long *)level_data + cell_index(w) + 1))

short calc_point_height(unsigned short x, unsigned short y)
{
    union CellBytes cell;
    LandPos *tile;
    int xf;
    int yf;
    LandPos *se;
    int h10;
    int h00;
    int h01;
    int h11;


    xf = (x & 0x1fe) >> 1;
    yf = (y & 0x1fe) >> 1;
    cell.b.x = (unsigned char)(x >> 8);
    cell.b.y = (unsigned char)(y >> 8);
    tile = (LandPos *)((long *)level_data + cell_index(cell.w));

    if (((cell.b.x & 0xfe) == 0xfe) || ((cell.b.y & 0xfe) == 0xfe)) {
        h00 = tile->height;
        cell.b.y += 2;
        h01 = cell_height(cell.w);
        cell.b.x += 2;
        h11 = cell_height(cell.w);
        cell.b.y -= 2;
        h10 = cell_height(cell.w);
    } else {
        se = tile + 128;
        h01 = se[0].height;
        se = se + 1;
        h11 = se[0].height;
        h00 = tile->height;
        h10 = se[-128].height;
    }


    if (!(tile->flags & 1)) {
        if (yf < xf) {
            if (h10 == h11 && h10 == h00) {
                return (short)h00;
            }
            return (short)(h00 + (((h11 - h10) * yf) >> 8) + (((h10 - h00) * xf) >> 8));
        }
        if (h01 == h00 && h11 == h01) {
            return (short)h00;
        }
        return (short)(h00 + (((h11 - h01) * xf) >> 8) + (((h01 - h00) * yf) >> 8));
    }

    if (xf + yf < 0x100) {
        if (h01 == h00 && h10 == h01) {
            return (short)h00;
        }
        h10 = h10 - h00;
        h01 = h01 - h00;
        h10 = (h10 * xf) >> 8;
        return (short)(h00 + h10 + ((h01 * yf) >> 8));
    }

    if (h11 == h01 && h10 == h11) {
        return (short)h11;
    }
    h10 = h10 - h11;
    h10 = (h10 * (0x100 - yf)) >> 8;
    h01 = h01 - h11;
    h01 = (h01 * (0x100 - xf)) >> 8;
    return (short)(h11 + h10 + h01);
}
