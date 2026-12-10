extern unsigned char image_data[];
extern int __stdcall QueryTarget8C(void *object);
extern void __fastcall InitSubState(void *state);

void __stdcall UpdateIfCurrent(void *object, int unused)
{
 if (object==*(void **)&image_data[0x895db7-0x402000])
   *(int *)&image_data[0x895db7-0x402000]=QueryTarget8C(object);
}

void InitStateBlock()
{
 image_data[0x9910ab-0x402000]=0;
 image_data[0x9910a8-0x402000]=0;
 image_data[0x9910a9-0x402000]=0;
 image_data[0x9910aa-0x402000]=0;
 image_data[0x9910ac-0x402000]=0;
 InitSubState(&image_data[0x9910b0-0x402000]);
 *(int *)&image_data[0x9910e4-0x402000]=0;
}
