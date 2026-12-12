// RVA 0x00183ef0, called by the pinned WinMainCRTStartup at 0x0015d819.
extern unsigned char image_data[];
extern void Set00052a6f0(long instance);
extern int Op7FE90(int first, int second);

extern "C" int __stdcall WinMain(long instance, long, char *, int)
{
    Set00052a6f0(instance);
    return Op7FE90(*(int *)&image_data[0x5e23f0 - 0x402000],
                   *(int *)&image_data[0x5e23f4 - 0x402000]);
}
