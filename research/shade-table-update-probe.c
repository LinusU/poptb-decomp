typedef unsigned char BYTE;
typedef long LONG;

extern BYTE terrain_flags_5d45ac;
extern BYTE *shade_out_5d45c4;
extern LONG shade_scroll_89d184;
extern BYTE *shade_index_5d45d0;
extern BYTE *palette_5d45c8;

void UpdateShadeTable(void)
{
    int x;
    int y;
    int v;
    int scaled;
    BYTE *out;

    if ((terrain_flags_5d45ac & 8) == 0)
        return;
    if ((terrain_flags_5d45ac & 0x10) == 0)
        return;
    out = shade_out_5d45c4;
    for (y = 0; y < 0x100; y++) {
        for (x = 0; x < 0x100; x++) {
            v = (signed char)shade_index_5d45d0[(((shade_scroll_89d184 + y) & 0xff) << 8)
                + ((shade_scroll_89d184 + x) & 0xff)];
            scaled = ((v * 425) & ~0x3fc) >> 2;
            *++out = palette_5d45c8[scaled + 0x4b80];
        }
    }
}
