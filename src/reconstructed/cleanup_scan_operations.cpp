extern unsigned char image_data[];

extern void T1a10free(void *node);
struct Obj1a10 {
 void *slots[0xde];
 void Cleanup1a();
};
void Obj1a10::Cleanup1a()
{
 int i=0xde;
 void **slot=slots;
 for (;i!=0;i--) {
   void *n=*slot;
   while (n!=0) {
     void *next=((void **)n)[1];
     T1a10free(n);
     n=next;
   }
   slot++;
 }
}

struct Obj5fe2f0 { void Op1ce(); };
void InitBlock1ce()
{
 *(int *)&image_data[0x5fe428-0x402000]=6;
 *(int *)&image_data[0x5fe420-0x402000]=0;
 *(int *)&image_data[0x5fe430-0x402000]=0;
 *(int *)&image_data[0x5fe418-0x402000]=0;
 *(int *)&image_data[0x5fe41c-0x402000]=0;
 *(int *)&image_data[0x5fe434-0x402000]=0;
 ((Obj5fe2f0 *)&image_data[0x5fe2f0-0x402000])->Op1ce();
}

extern void T1b4f0(unsigned char value, int a, int b, int c);
void Op1b4f0()
{
 if ((image_data[0x89c661-0x402000]&8)==0) {
   unsigned char b=image_data[0x89c6f0-0x402000];
   *(int *)&image_data[0x89c665-0x402000]|=0x8000000;
   T1b4f0(b,0x4a,0x36,0);
 } else {
   *(int *)&image_data[0x89c661-0x402000]|=0x20;
 }
}

extern void T3820a(void *object);
extern void T3820b(unsigned char value, int a, int b);
extern void T3820c(void *object);
struct Obj382 {
 char pad[0x14];
 char byte14;
 char pad2[0xaf-0x15];
 unsigned char byteaf;
};
void Op3820(void *object)
{
 Obj382 *obj=(Obj382 *)object;
 if ((obj->byte14&0x40)==0) {
   T3820a(object);
   if (obj->byteaf!=0xff)
     T3820b(obj->byteaf,4,1);
 }
 T3820c(object);
}

extern void Tc8e0a(void *table);
extern void Tc8e0b(int a, int b, int c, int d);
void OpC8e0()
{
 if (image_data[0x89ce39-0x402000]==0)
   return;
 Tc8e0a((void *)&image_data[0x5a6170-0x402000]);
 Tc8e0b(6,3,0,0);
 image_data[0x89ce39-0x402000]=0;
}
