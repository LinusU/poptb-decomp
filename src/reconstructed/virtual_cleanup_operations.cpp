extern unsigned char image_data[];
typedef int (__stdcall *FPVC)(void *);
struct Obj14e {
 virtual ~Obj14e();
 virtual void v1();
 virtual void v2();
 virtual void v3();
 virtual void v4();
 virtual void v5();
 virtual void v6();
 virtual void v7();
 Obj14e *next;
 int pad8;
 int fc;
 int M();
};
int Obj14e::M()
{
 int rr=(*(FPVC volatile *)&image_data[0xd0c6b4-0x402000])(&fc);
 if (rr<=0) {
  v7();
  if (next) {
   next->M();
   next=0;
  }
  delete this;
  return 0;
 }
 return fc;
}
struct Obj156 {
 virtual ~Obj156();
 virtual void v1();
 virtual void v2();
 virtual void v3();
 virtual void v4();
 virtual void v5();
 virtual void v6();
 virtual void v7();
 virtual void v8();
 virtual void v9();
 virtual void v10();
 virtual void v11();
 virtual void v12();
 Obj156 *next;
 int pad8;
 int fc;
 int M();
};
int Obj156::M()
{
 int rr=(*(FPVC volatile *)&image_data[0xd0c6b4-0x402000])(&fc);
 if (rr<=0) {
  v12();
  if (next) {
   next->M();
   next=0;
  }
  delete this;
  return 0;
 }
 return fc;
}
