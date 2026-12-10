extern unsigned char image_data[];
void TailTarget1();
void TailTarget2();

void ModeTailDispatch()
{
 if (*(int *)&image_data[0xa6905c-0x402000]) {
   TailTarget1();
   return;
 }
 if (image_data[0x5fc9f5-0x402000] & 1) {
   *(int *)&image_data[0x5fc9f4-0x402000] &= 0xfffffeff;
   TailTarget2();
 }
}
