extern unsigned char image_data[];

typedef int (__stdcall *FP13)(int,void *,int,int,int,int *);
struct Obj12a13 {
 int f0;
 int M(void *p);
};
int Obj12a13::M(void *p)
{
 int local;
 if (p && f0) {
   int r=(*(FP13 volatile *)&image_data[0xd0c58c-0x402000])(f0,p,0,0,0,&local);
   if (r==0)
     return local;
   return 0;
 }
 return 0;
}

typedef int (__stdcall *FPga)(char *);
typedef int (__stdcall *FPgp)(int,char *);
typedef int (__stdcall *FPx)(int);
extern void Tjmp161v();
void Op161820()
{
 int h=(*(FPga volatile *)&image_data[0xd0c68c-0x402000])((char *)&image_data[0x59324c-0x402000]);
 if (h) {
   int r=(*(FPgp volatile *)&image_data[0xd0c660-0x402000])(h,(char *)&image_data[0x593230-0x402000]);
   if (r) {
     (*(FPx)r)(0);
     return;
   }
 }
 Tjmp161v();
}
