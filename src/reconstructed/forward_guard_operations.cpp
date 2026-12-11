extern void TA260(int,int,int);
extern void TAf50(int,int,int);
void Op1516c0(int a,int b,int c)
{
 TA260(a,b,c);
 TAf50(a,b,c);
}

extern int TBc210(void *);
extern void TBb210(void *, void *);
extern unsigned char image_data[];
int Op151440(void *a,void *b)
{
 int r;
 if (!a || !b)
   return 0;
 r=TBc210(b);
 if (!r)
   TBb210(a,(void *)&image_data[0x5e1748-0x402000]);
 return r;
}

extern void TD5950();
extern void TD5990(int);
typedef void (*FPd)(int);
void Op15d870(int a)
{
 if (*(int *)&image_data[0x5e242c-0x402000]==1)
   TD5950();
 TD5990(a);
 (*(FPd volatile *)&image_data[0x5e2428-0x402000])(0xff);
}
