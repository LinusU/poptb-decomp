extern unsigned char image_data[];

extern void Tf1b90(void *object);
void ClearFlagAndForward(void *object)
{
 *(int *)((char *)object+0x93d)&=~0x10000;
 Tf1b90(object);
}

extern void T151390(void *first, void *second, void *third);
void ConditionalConfigure151(void *a, void *b)
{
 if (a!=0)
   T151390((void *)&image_data[0x5e2480-0x402000],(void *)&image_data[0x5e1734-0x402000],b);
}

extern void T1594f0(void *object);
int __stdcall CallAndDecrement(void *object)
{
 if (object!=0)
   T1594f0(object);
 *(int *)&image_data[0x5e22f8-0x402000]-=1;
 return 1;
}

struct Obj159 {
 char pad[0x10];
 void *field10;
 int field14;
 int field18;
 int StoreForward(void *value);
};
extern void *T159fa0(void *value);
int Obj159::StoreForward(void *value)
{
 void *result;
 field10=value;
 result=T159fa0(value);
 field14=(int)result;
 field18=(int)result;
 return 0;
}

struct Sub174 {
 void Close();
};
struct Obj174f {
 char pad[0xc];
 Sub174 *field_c;
 int field_10;
 void CloseAndClear();
};
void Obj174f::CloseAndClear()
{
 Sub174 *f=field_c;
 if (f!=0) {
   f->Close();
   field_c=0;
   field_10=0;
 }
}

extern void T6e910(int a, int b, int c, int d);
void ForwardWordPair6e()
{
 short w1=*(short *)&image_data[0x89c6d1-0x402000];
 short w2=*(short *)&image_data[0x89c6cf-0x402000];
 T6e910(0,0,w2,w1);
}

struct Sub176 {
 virtual void v0();
 virtual void v1();
 virtual void v2();
 virtual void v3();
};
struct Obj176d {
 char pad[0x2c];
 Sub176 *field2c;
 void ReleaseForward();
 void Forward();
};
void Obj176d::ReleaseForward()
{
 Sub176 *f=field2c;
 if (f!=0) {
   f->v3();
   field2c=0;
 }
 Forward();
}
