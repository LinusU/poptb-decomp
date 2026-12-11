extern unsigned char image_data[];

typedef int (__stdcall *FP780)(int,void *);
struct Obj175 {
 int f0;
 int M();
};
int Obj175::M()
{
 int r;
 if (f0==-1)
   return 0;
 r=(*(FP780 volatile *)&image_data[0xd0c91c-0x402000])(f0,(char *)this+4);
 return r==0;
}

extern int __stdcall TA7a0(int);
typedef int (__stdcall *FP7a0)(int,int);
struct Obj175b {
 int f0;
 int M(int a);
};
int Obj175b::M(int a)
{
 int r;
 if (f0==-1)
   return 0;
 r=(*(FP7a0 volatile *)&image_data[0xd0c924-0x402000])(f0,TA7a0(a));
 return r==0;
}

extern void TB560(int);
typedef int (__stdcall *FP560)(int,int);
struct Obj175c {
 int pad[3];
 int f0c;
 int f10;
 void Release();
};
void Obj175c::Release()
{
 if (*(int *)((char *)this+0xc)!=0) {
   (*(FP560 volatile *)&image_data[0xd0c934-0x402000])(*(int *)((char *)this+0xc),0);
   *(int *)((char *)this+0xc)=0;
 }
 if (*(int *)((char *)this+8)!=0) {
   TB560(*(int *)((char *)this+8));
   *(int *)((char *)this+8)=0;
 }
}

extern int TCc20();
typedef int (__stdcall *FPc20a)(int,int,int);
typedef int (__stdcall *FPc20b)(int);
int Op162c20()
{
 int h=(*(FPc20a volatile *)&image_data[0xd0c648-0x402000])(0,0x1000,0);
 *(int *)&image_data[0xd0a880-0x402000]=h;
 if (!h)
   return 0;
 if (!TCc20()) {
   (*(FPc20b volatile *)&image_data[0xd0c64c-0x402000])(*(int *)&image_data[0xd0a880-0x402000]);
   return 0;
 }
 return 1;
}
