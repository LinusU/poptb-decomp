extern unsigned char image_data[];
typedef int (__stdcall *FPae0)(int,int,int);
typedef int (__stdcall *VT11)(int,int,int);
void OpB0ae0()
{
 if (*(int *)&image_data[0x5cdc44-0x402000]==0) {
  (*(FPae0 volatile *)&image_data[0xd0c8a0-0x402000])(*(int *)&image_data[0x5cdc4c-0x402000],0,0);
  return;
 }
 int r;
 do {
  r=(*(VT11 *)((char *)**(int **)&image_data[0x98ea28-0x402000]+0x2c))(
   *(int *)&image_data[0x98ea28-0x402000],
   *(int *)&image_data[0x98f13c-0x402000],
   1);
 } while (r==(int)0x887601ae || r==(int)0x8876021c);
}
