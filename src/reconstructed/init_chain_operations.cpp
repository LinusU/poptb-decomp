extern unsigned char image_data[];
#define G32(a) (*(int *)&image_data[(a)-0x402000])
extern void T29c20a();
extern void T29c20b();
extern void T29c20c(char *a, char *b);
extern void T29c20d(char *a, int x, int y, char *b);
extern void T29c20e();
void Init29c20()
{
 T29c20a();
 T29c20b();
 T29c20c((char *)&image_data[0x89cd23-0x402000],(char *)&image_data[0x892713-0x402000]);
 char *local;
 T29c20d((char *)&image_data[0x89cd23-0x402000],(int)G32(0x87eff8),0x400,(char *)&local);
 T29c20e();
}

extern void T2ced0a();
extern void T2ced0b();
extern void T2ced0c();
void Chain2ced0()
{
 G32(0x749d10)=G32(0x5fc9ac);
 G32(0x749d14)=G32(0x5fc9c8);
 T2ced0a();
 T2ced0b();
 T2ced0c();
 T2ced0a();
}
