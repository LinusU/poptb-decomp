extern unsigned char image_data[];
extern int T93210x();
extern void T54120x();
extern void T126650x(int);
typedef void (*FPhook)(int);
void OpFE9A0()
{
 if (!*(int *)&image_data[0xa69060-0x402000]) return;
 if (T93210x())
  T54120x();
 T126650x(*(int *)&image_data[0xa69060-0x402000]);
 *(int *)&image_data[0xa6905c-0x402000]=0;
 *(int *)&image_data[0xa69060-0x402000]=0;
 *(int *)&image_data[0xa69064-0x402000]=0;
 *(int *)&image_data[0xa69068-0x402000]=0;
 if (*(int *)&image_data[0xa6906c-0x402000])
  (*(FPhook volatile *)&image_data[0xa6906c-0x402000])(0);
 *(int *)&image_data[0xa6906c-0x402000]=0;
}
