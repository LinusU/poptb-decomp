extern unsigned char image_data[];
void CdeclTarget(void *first, void *second);

void InvokeWhenEmpty(int arg)
{
 if (arg==0) {
   short *owner=*(short **)&image_data[0x5d8b8c-0x402000];
   if (*owner==0) {
     int index=*(int *)&image_data[0x5d8b88-0x402000];
     void *first=*(void **)&image_data[0x5d8b8c-0x402000];
     void *second=((void **)&image_data[0x972ba8-0x402000])[index];
     CdeclTarget(first,second);
   }
 }
}
