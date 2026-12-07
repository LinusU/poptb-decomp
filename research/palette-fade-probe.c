typedef unsigned char BYTE;
typedef long LONG;

extern BYTE terrain_flags_5d45ac;
extern BYTE *palette_5d45cc;
extern BYTE *palette_src_87eff8;

extern void PaletteLock_4a32d0(long, BYTE *);
extern void PaletteUnlock_4a32d0b(long, BYTE *);
extern BYTE NearestColor_526660(BYTE *, int, int, int);

void GenerateFadeRamps(void)
{
    BYTE used[256];
    int step;
    int i;
    int row;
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
    for (row = 0; row < 10; row++) {
        for (i = 0x80; i != 0; i--) {
            base++;
            used[(unsigned char)base[-1]] = (unsigned char)row + 1;
        }
    }
    base = palette_5d45cc + 0x800;
    for (row = 0x10; row != 0; row--) {
        for (i = 0x80; i != 0; i--) {
            base++;
            used[(unsigned char)base[-1]] = 0;
        }
    }
    out = (BYTE *)0x88e000;
    for (step = 0; step < 0x10; step++) {
        src = palette_src_87eff8;
        PaletteLock_4a32d0(0, src);
        for (i = 0; i < 0x100; i++) {
            if (used[i] == 0) {
                *out = 0;
            } else {
                r = (src[0] - palette_src_87eff8[0]) * step / 15 + src[0];
                g = (src[1] - palette_src_87eff8[1]) * step / 15 + src[1];
                b = (src[2] - palette_src_87eff8[2]) * step / 15 + src[2];
                *out = NearestColor_526660(palette_src_87eff8, r, g, b);
            }
            src += 4;
            out++;
        }
        PaletteUnlock_4a32d0b(1, palette_src_87eff8);
    }
}
