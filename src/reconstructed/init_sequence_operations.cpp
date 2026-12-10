extern unsigned char image_data[];
extern void Target439A();
extern void Target439B(char *name);
extern void *Alloc5D(int size);
extern void Register5D(char *name);

void InitModeFlags439()
{
 *(short *)&image_data[0x895dce-0x402000]=0x100;
 char v=image_data[0x895dd0-0x402000];
 image_data[0x895dd1-0x402000]=v;
 image_data[0x895dd2-0x402000]=v;
 Target439A();
 Target439B((char *)&image_data[0x87cb03-0x402000]);
}

void InitResources5D()
{
 *(int *)&image_data[0x749ecc-0x402000]=0x40;
 *(int *)&image_data[0x749ec0-0x402000]=(int)Alloc5D(0x100);
 *(int *)&image_data[0x749ec4-0x402000]=0;
 *(int *)&image_data[0x749ec8-0x402000]=0;
 Register5D((char *)&image_data[0x45d8b0-0x402000]);
}
