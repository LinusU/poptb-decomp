extern unsigned char image_data[];
extern void NotifyFa1();
extern void NotifyFa2(void *field);
struct ObjFa {
 char pad4[4];
 void *f4;
 char pad8[0x84];
 void *f8c;
};

void DispatchNotify()
{
 if (*(char *)((char *)(*(ObjFa **)&image_data[0x5d9da0-0x402000])->f4+1) & 1)
   NotifyFa1();
 else
   NotifyFa2((*(ObjFa **)&image_data[0x5d9da0-0x402000])->f8c);
 *(int *)(*(ObjFa **)&image_data[0x5d9da0-0x402000])->f4 ^= 0x100;
}
