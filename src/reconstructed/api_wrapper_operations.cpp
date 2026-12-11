extern unsigned char image_data[];

typedef int (__stdcall *FPa0)(int,int,int,int,int *);
int Op12a000(int a,int b)
{
 int local;
 int r=(*(FPa0 volatile *)&image_data[0xd0c584-0x402000])(b,a,0,0,&local);
 if (r==0)
   return local;
 return 0;
}

typedef int (__stdcall *FPa3)(int,int,int,int,int,int,int,int *,int);
int Op12a030(int a,int b,int c)
{
 int local;
 int f=0;
 if (c!=0)
   f=1;
 int r=(*(FPa3 volatile *)&image_data[0xd0c594-0x402000])(b,a,0,0,f,0xf003f,0,&local,0);
 if (r==0)
   return local;
 return 0;
}
