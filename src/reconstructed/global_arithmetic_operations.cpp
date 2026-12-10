extern unsigned char image_data[];

int Op21ff0()
{
 if (*(int *)&image_data[0x6513c8-0x402000]<=*(int *)&image_data[0x6513d0-0x402000]) {
   *(int *)&image_data[0x6513d0-0x402000]-=*(int *)&image_data[0x6513c8-0x402000];
   return *(int *)&image_data[0x6513c4-0x402000];
 }
 *(int *)&image_data[0x6513d0-0x402000]+=*(int *)&image_data[0x6513cc-0x402000];
 return *(int *)&image_data[0x6513c0-0x402000];
}

#pragma pack(1)
struct Ent6 {
 unsigned int key;
 unsigned short word4;
};
#pragma pack()
short ScanWord4c6(unsigned int key)
{
 int count=*(int *)&image_data[0x684508-0x402000];
 Ent6 *entries=(Ent6 *)&image_data[0x684222-0x402000];
 for (int i=1;count>=i;i++) {
   if (entries[i-1].key==key)
     return i;
 }
 return 0;
}
