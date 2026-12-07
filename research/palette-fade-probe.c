typedef unsigned char BYTE;
typedef long LONG;

extern BYTE terrain_flags_5d45ac;
extern BYTE *palette_5d45cc;
extern BYTE *palette_src_87eff8;

extern void PaletteOp_4a32d0(long, BYTE *);
extern BYTE NearestColor_526660(BYTE *, int, int, int);

void GenerateFadeRamps(void)
{
    BYTE used[256];
    int step;
    int i;
    int rows;
    int count;
    BYTE *src;
    BYTE *out;
    BYTE *base;
    int r;
    int g;
    int b;

    if ((terrain_flags_5d45ac & 8) == 0)
        return;
    for (i = 0; i < 64; i++)
        ((long *)used)[i] = 0;
    base = palette_5d45cc + 0x1b00;
    rows = 10;
    do {
        count = 0x80;
        do {
            base++;
            used[(unsigned char)base[-1]] = 1;
            count--;
        } while (count != 0);
        rows--;
    } while (rows != 0);
    base = palette_5d45cc + 0x800;
    rows = 0x10;
    do {
        count = 0x80;
        do {
            base++;
            used[(unsigned char)base[-1]] = 0;
            count--;
        } while (count != 0);
        rows--;
    } while (rows != 0);
    step = 0;
    out = (BYTE *)0x88e000;
    do {
        src = palette_src_87eff8;
        PaletteOp_4a32d0(0, src);
        i = 0;
        do {
            if (used[i] == 0) {
                *out = 0;
            } else {
                r = (src[0] - palette_src_87eff8[0]) * step / 15 + src[0];
                g = (src[1] - palette_src_87eff8[1]) * step / 15 + src[1];
                b = (src[2] - palette_src_87eff8[2]) * step / 15 + src[2];
                *out = NearestColor_526660(palette_src_87eff8, r, g, b);
            }
            i++;
            src += 4;
            out++;
        } while (i < 0x100);
        PaletteOp_4a32d0(1, palette_src_87eff8);
        step++;
    } while (step < 0x10);
}
