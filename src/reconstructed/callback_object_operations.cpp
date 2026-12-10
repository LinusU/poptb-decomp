extern unsigned char image_data[];

extern void Direct151(void *object, void *arg);
struct DObj40 {
 char pad[0x40];
 void (*cb)(void *, void *);
};
void NotifyPair(void *object, void *arg)
{
 if (((DObj40 *)object)->cb!=0)
   ((DObj40 *)object)->cb(object,arg);
 Direct151(object,arg);
}

extern void T1b10a(void *object);
extern void T1b10b(void *object);
void UpdateWhenClear(void *object, char v)
{
 if (!(*(char *)((char *)object+0xe) & 0x10)) {
   T1b10a(object);
   *(char *)((char *)object+0x2c)=v;
   T1b10b(object);
 }
}

extern void FreeBa5(void *object);
void FreeAndClearBa5()
{
 if (*(int *)&image_data[0x8922d8-0x402000]!=0) {
   FreeBa5(*(void **)&image_data[0x8922d8-0x402000]);
   *(int *)&image_data[0x8922d8-0x402000]=0;
 }
}

struct Pair9d {
 void *a;
 void *b;
};
extern void T9d01(void *pair);
void ForwardPairLocal(void *a, void *b)
{
 Pair9d p;
 p.a=a;
 p.b=b;
 T9d01(&p);
}

struct Holder129 {
 void *field0;
 int CloseAndClear();
};
int Holder129::CloseAndClear()
{
 void *p=field0;
 if (p!=0) {
   int r=((int (__stdcall *)(void *))*(void **)&image_data[0xd0c588-0x402000])(p);
   if (r!=0)
     return -1;
 }
 field0=0;
 return 0;
}
