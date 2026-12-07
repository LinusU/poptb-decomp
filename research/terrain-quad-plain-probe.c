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
extern SHORT light_table_5d45b8[];
extern BYTE shade_table_5d45c8[];
extern BYTE palette_table_5d45cc[];
extern LONG texture_base_5d45d0;

union CellBytes {
    unsigned short w;
    struct { unsigned char x; unsigned char y; } b;
};

#define cell_index(w) (((w) & 0xfe) << 1 | ((w) & 0xfe00))
#define cell_ptr(w) ((LandPos *)((long *)level_data + cell_index(w)))

void TerrainQuadPlain(unsigned short packed, long offset)
{
    union CellBytes pos;
    LandPos *tile;
    int bright1, bright2, bright3, bright4;
    int height1, height2, height3, height4;
    int cliff1, cliff2, cliff3, cliff4;
    int cliffbyte;
    int bevert, behoriz, bdiag, bacc;
    int hevert, hehoriz, hdiag, hacc;
    int cevert, cehoriz, cdiag, cacc;
    int hrun, brun, crun;
    int tx, ty;
    unsigned char *tex;
    unsigned char *out;
    int rows, cols;
    int hi, texel, light, prod, frac, shade, pix, block;

    pos.w = packed;

    tile = cell_ptr(pos.w);
    bright1 = tile->brightness;
    height1 = tile->height + 0x4b;
    cliffbyte = tile->cliff_index;
    if (cliffbyte != 0)
        height1 += 0x4b;
    if (height1 > 0x3fe)
        height1 = 0x3fe;
    cliff1 = cliffbyte;

    pos.b.x += 2;
    tile = cell_ptr(pos.w);
    bright2 = tile->brightness;
    height2 = tile->height + 0x4b;
    cliffbyte = tile->cliff_index;
    if (cliffbyte != 0)
        height2 += 0x4b;
    if (height2 > 0x3fe)
        height2 = 0x3fe;
    cliff2 = cliffbyte;

    pos.b.y += 2;
    tile = cell_ptr(pos.w);
    bright3 = tile->brightness;
    height3 = tile->height + 0x4b;
    cliffbyte = tile->cliff_index;
    if (cliffbyte != 0)
        height3 += 0x4b;
    if (height3 > 0x3fe)
        height3 = 0x3fe;
    cliff3 = cliffbyte;

    pos.b.x -= 2;
    tile = cell_ptr(pos.w);
    bright4 = tile->brightness;
    height4 = tile->height + 0x4b;
    cliffbyte = tile->cliff_index;
    if (cliffbyte != 0)
        height4 += 0x4b;
    if (height4 > 0x3fe)
        height4 = 0x3fe;
    cliff4 = cliffbyte;

    bevert = (bright4 - bright1) << 13;
    behoriz = (bright2 - bright1) << 13;
    bdiag = (((bright3 - bright4) << 13) - behoriz) >> 3;
    bacc = bright1 << 16;

    hevert = (height4 - height1) << 13;
    hehoriz = (height2 - height1) << 13;
    hdiag = (((height3 - height4) << 13) - hehoriz) >> 3;
    hacc = height1 << 16;

    cevert = (cliff4 - cliff1) << 13;
    cehoriz = (cliff2 - cliff1) << 13;
    cdiag = (((cliff3 - cliff4) << 13) - cehoriz) >> 3;
    cacc = cliff1 << 16;

    ty = (pos.b.y & 0xe) >> 1;
    tx = (pos.b.x & 0xe) >> 1;
    tex = (unsigned char *)((ty * 256 + tx) * 32 + texture_base_5d45d0);
    out = (unsigned char *)offset;

    rows = 8;
    do {
        hrun = hacc;
        brun = bacc;
        crun = cacc;
        cols = 8;
        do {
            hi = hrun >> 16;
            texel = (signed char)*tex;
            light = light_table_5d45b8[hi];
            prod = light * texel;
            prod = (prod & ~0x3ff) >> 2;
            frac = (hrun & ~0xff00) >> 8;
            prod += frac;
            shade = (texel >> 2) + (brun >> 16);
            if (shade < 0)
                shade = 0;
            else if (shade > 0xff)
                shade = 0xff;
            prod += shade;
            pix = shade_table_5d45c8[prod];
            block = (crun >> 0x12) << 7;
            pix = palette_table_5d45cc[pix + block];
            *out++ = pix;
            tex += 4;
            hrun += hehoriz;
            brun += behoriz;
            crun += cehoriz;
        } while (--cols != 0);
        out += 0xf8;
        tex += 0x3e0;
        bacc += bevert;
        hacc += hevert;
        cacc += cevert;
        behoriz += bdiag;
        hehoriz += hdiag;
        cehoriz += cdiag;
    } while (--rows != 0);
}
