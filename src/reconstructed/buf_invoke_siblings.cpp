extern int T125e00(char *,int,int);
extern unsigned char image_data[];

typedef int (__stdcall *FPa)(char *,int);
int Op1262a0(int p1)
{
 T125e00((char *)&image_data[0xd05420-0x402000],0x104,p1);
 int r=(*(FPa volatile *)&image_data[0xd0c790-0x402000])((char *)&image_data[0xd05420-0x402000],0);
 return (r==0) ? -1 : 0;
}

typedef int (__stdcall *FPb)(char *);
int Op1262d0(int p1)
{
 T125e00((char *)&image_data[0xd05420-0x402000],0x104,p1);
 int r=(*(FPb volatile *)&image_data[0xd0c764-0x402000])((char *)&image_data[0xd05420-0x402000]);
 return (r==0) ? -1 : 0;
}

typedef int (__stdcall *FPc)(char *,int);
int Op1263d0(int p1)
{
 char buf[260];
 T125e00(buf,0x104,p1);
 int r=(*(FPc volatile *)&image_data[0xd0c7ac-0x402000])(buf,*(int *)(buf+0x10c));
 return (r==0) ? -1 : 0;
}

typedef int (__stdcall *FPd)(char *);
int Op1264c0(int p1)
{
 char buf[260];
 T125e00(buf,0x104,p1);
 int r=(*(FPd volatile *)&image_data[0xd0c7a8-0x402000])(buf);
 if (r==-1)
   return 0;
 return r&0x10;
}
