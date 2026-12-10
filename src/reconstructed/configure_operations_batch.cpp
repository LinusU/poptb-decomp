extern unsigned char image_data[];

extern void Ta41b0(void *first, void *second, int third);
void ConfigureStoreA41(void *object)
{
 *(int *)&image_data[0x5cd928-0x402000]=1;
 Ta41b0((void *)&image_data[0x98e5c8-0x402000],object,0x100);
}

extern void T78c00a(void *object);
extern void T78c00b(void *object);
struct Obj78c {
 char pad[0xe];
 char byte0e;
 char pad2[0x2c-0xf];
 char byte2c;
};
void ConditionalPair78c(void *object)
{
 Obj78c *obj=(Obj78c *)object;
 if ((obj->byte0e&0x10)==0) {
   T78c00a(object);
   obj->byte2c=0x4a;
   T78c00b(object);
 }
}

struct ObjB01 {
 void *field0;
 void *field4;
 void *field8;
 void *ConfigureTriple();
};
extern void Tb0140(void *a, void *b, void *c, void *d, void *e);
void *ObjB01::ConfigureTriple()
{
 Tb0140((void *)&image_data[0x98f340-0x402000],(void *)&image_data[0x5cdc58-0x402000],field0,field4,field8);
 return (void *)&image_data[0x98f340-0x402000];
}

extern void T151360a(void *first, void *second, void *third);
extern void T151360b(void *object, int mode);
void TwoStageConfigure151(void *a, void *b, void *c)
{
 T151360a((void *)&image_data[0x5e2480-0x402000],(void *)&image_data[0x5e1720-0x402000],b);
 T151360b(a,1);
}

struct Obj1598 {
 virtual void v0();
 virtual void v1();
 virtual void v2();
 virtual void v3();
 virtual void v4();
 virtual void v5();
 virtual void v6();
 virtual void v7();
 void ForwardTriplet(void *a, void *b);
};
extern void T1598a0(void *object, void *a, void *b);
void Obj1598::ForwardTriplet(void *a, void *b)
{
 v7();
 T1598a0((char *)this+0x10,a,b);
}

extern void *Tf3590(void *object);
int TestByteChain(void *a, void *b)
{
 void *r=Tf3590(b);
 if (r!=0 && (*(char *)((char *)r+0x6d)&1)!=0)
   return 1;
 return 0;
}
