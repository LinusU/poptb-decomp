extern unsigned char image_data[];
extern int TB1();
extern int TB2(int);
extern int TB3(int);
typedef void (*HV)();
typedef int (__stdcall *FP3e0)(int);
void Op1853e0()
{
 if (*(int *)&image_data[0x5e2378-0x402000])
  (*(HV volatile *)&image_data[0x5e2378-0x402000])();
 int p=TB1();
 if (!p)
  TB2(0x10);
 int h=*(int *)(p+4);
 if (h!=-1)
  (*(FP3e0 volatile *)&image_data[0xd0c7a4-0x402000])(h);
 TB3(p);
 (*(FP3e0 volatile *)&image_data[0xd0c664-0x402000])(0);
}
