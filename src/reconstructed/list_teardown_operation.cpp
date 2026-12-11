extern unsigned char image_data[];
extern void TA9(void *);
void OpA9bf0()
{
 if (*(int *)&image_data[0x98e7f0-0x402000])
  TA9(*(void **)&image_data[0x98e7f0-0x402000]);
 if (*(int *)&image_data[0x98e7f4-0x402000]) {
  int nxt;
  do {
   int cur=*(int *)&image_data[0x98e7f4-0x402000];
   nxt=*(int *)(cur+6);
   TA9((void *)cur);
   *(int *)&image_data[0x98e7f4-0x402000]=nxt;
  } while (nxt);
 }
}
