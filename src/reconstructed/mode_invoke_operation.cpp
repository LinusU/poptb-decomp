extern unsigned char image_data[];
#define G32(a) (*(int *)&image_data[(a)-0x402000])
extern void Tb9150(int a, short w, unsigned char b, int z, int o);
void InvokeB9150()
{
 if (!(image_data[0x895dd6-0x402000]&1))
   return;
 signed char idx=*(signed char *)&image_data[0x895de0-0x402000];
 Tb9150(G32(0x895dd4),*(short *)&image_data[0x5a8858-0x402000+idx*18],image_data[0x895de5-0x402000],0,1);
}
