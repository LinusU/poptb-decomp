extern unsigned char image_data[];

extern void T25140(void *a, void *b, void *c);
struct Obj251 {
 void **data;
 int count;
 int field8;
 int capacity;
 void Append251(void *value);
};
void Obj251::Append251(void *value)
{
 if (count==capacity) {
   T25140(data,(char *)data+4,(void *)(capacity*4-4));
   count--;
 }
 data[count]=value;
 count++;
 field8=count;
}

extern int T1b520();
void ZeroSlot1b520(char index)
{
 int *p=(int *)&image_data[0x969dc6-0x402000+index*48];
 for (int i=0xc;i!=0;i--)
   *p++=0;
 *(int *)&image_data[0x969dc2-0x402000]=T1b520();
}
