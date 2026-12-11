extern unsigned char image_data[];
typedef int (__stdcall *FP5e0)(int,int,int,int);
typedef int (__stdcall *FP460)(void *);
struct Emb176 {
 char x[0x50];
 void Ctorish();
};
struct Obj176 {
 char d0[0x28];
 Emb176 emb;
 char d1[0x1c];
 Obj176 *M();
 void M1();
};
Obj176 *Obj176::M()
{
 M1();
 emb.Ctorish();
 *(int *)this=(int)&image_data[0x594388-0x402000];
 *(int *)((char *)this+0x24)=0;
 *(int *)((char *)this+0x10)=0;
 *(int *)((char *)this+0x6c)=0;
 *(int *)((char *)this+0x74)=0;
 *(int *)((char *)this+0x90)=0;
 *(char *)((char *)this+0x20)=0;
 *(int *)((char *)this+0x70)=0x64;
 (*(FP460 volatile *)&image_data[0xd0c6f4-0x402000])((char *)this+0x78);
 return this;
}
struct Obj16e {
 char d[0x14];
 int M();
 int N();
};
int Obj16e::M()
{
 if (*(short *)this==0)
  return 0x190;
 N();
 int r=(*(FP5e0 volatile *)&image_data[0xd0c8f0-0x402000])((int)*(unsigned short *)this,0x808,0,0);
 if (r)
  return 0x193;
 *(int *)((char *)this+0xc)=0;
 *(int *)((char *)this+0x10)&=-3;
 return 0;
}
