typedef unsigned char BYTE;
typedef long LONG;
typedef unsigned long ULONG;

extern LONG terrain_flags_5d45ac;
extern BYTE display_mode_895da4[4];
extern BYTE path_table_89cd20[];
extern BYTE strings_5d45f0[];
extern ULONG res_9bcd98[4];
extern ULONG res_9bcfb0[4];
extern LONG rescopy_9bcfc4;
extern LONG rescopy_9bcfcc;

extern void Close_4a3200(void);
extern void Free_4a3d20(void);
extern long Open_5001b0(const void *, void *);
extern long Read_527380(const void *, void *, void *);
extern void CloseRes_5274f0(void *);
extern void Fmt_55b450(void *, const void *, long);

void ResourceInit(int mode)
{
    char buf[0x80];
    LONG f;

    if (mode != 0) {
        f = terrain_flags_5d45ac;
        if ((f & 1) != 0) {
            f &= 2;
            if (f != 0 && (display_mode_895da4[3] & 0x80) != 0) return;
            if (f == 0 && (display_mode_895da4[3] & 0x80) == 0) return;
            ResourceInit(0);
        }
        Close_4a3200();
        Free_4a3d20();
        Open_5001b0(path_table_89cd20 + 3, (strings_5d45f0 + 0x6c));
        Read_527380(path_table_89cd20 + 3, (strings_5d45f0 + 0x5c), res_9bcd98);
        rescopy_9bcfcc = res_9bcd98[1];
        if ((display_mode_895da4[3] & 0x80) != 0) {
            Close_4a3200();
            Free_4a3d20();
            Open_5001b0(path_table_89cd20 + 3, (strings_5d45f0 + 0x50));
            Read_527380(path_table_89cd20 + 3, (strings_5d45f0 + 0x5c), res_9bcfb0);
            rescopy_9bcfc4 = res_9bcfb0[1];
            terrain_flags_5d45ac |= 2;
        } else {
            Close_4a3200();
            Free_4a3d20();
            Open_5001b0(path_table_89cd20 + 3, (strings_5d45f0 + 0x44));
            Read_527380(path_table_89cd20 + 3, (strings_5d45f0 + 0x5c), res_9bcfb0);
            rescopy_9bcfc4 = res_9bcfb0[1];
            terrain_flags_5d45ac &= ~2;
        }
        Fmt_55b450(buf, strings_5d45f0, (long)(res_9bcfb0[2] >> 10));
        terrain_flags_5d45ac |= 1;
        return;
    }
    if ((terrain_flags_5d45ac & 1) != 0) {
        CloseRes_5274f0(res_9bcfb0);
        CloseRes_5274f0(res_9bcd98);
        terrain_flags_5d45ac &= ~1;
    }
}
