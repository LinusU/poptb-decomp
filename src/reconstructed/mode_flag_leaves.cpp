extern unsigned char image_data[];

void AdjustModeFlags()
{
 *(int *)&image_data[0x895da8-0x402000] &= ~4;
 if (image_data[0x895da8-0x402000] & 2) {
   if (!(image_data[0x89c666-0x402000] & 2))
     *(int *)&image_data[0x895da8-0x402000] |= 4;
   if (image_data[0x895da8-0x402000] & 2) {
     image_data[0x96ead2-0x402000] |= 1;
     return;
   }
 }
 image_data[0x96ead2-0x402000] &= ~1;
}

int SelectModeStore(int arg1, int arg2)
{
 if (arg1!=1) {
   if (arg2!=0)
     *(int *)&image_data[0x5cd938-0x402000]=1;
   return 1;
 }
 *(int *)&image_data[0x5cd938-0x402000]=-1;
 return 1;
}
