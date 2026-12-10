extern unsigned char image_data[];

extern void T29c00a();
extern void T29c00b();
extern void T29c00c(void *object, int size);
void Init29c()
{
 T29c00a();
 T29c00b();
 T29c00c(*(void **)&image_data[0x59df0c-0x402000],0xc8000);
}

extern void T58b00(void *pair);
void InitPair58b()
{
 int pair[2];
 pair[0]=0x64;
 pair[1]=0x64;
 T58b00(pair);
}

extern int __stdcall T176140(int a, int b, int c);
struct Obj176b {
 char pad[0x10];
 void *field10;
 void Op176();
};
void Obj176b::Op176()
{
 void *p=field10;
 if (p!=0)
   ((int (__stdcall *)(void *,int))*(void **)&image_data[0xd0c8f8-0x402000])(p,T176140(0xb0,0x7b,0));
}

extern void T2cd30a();
extern void T2cd30b();
extern void T2cd30c();
void Op2cd3()
{
 *(short *)&image_data[0x89ce7a-0x402000]=-1;
 T2cd30a();
 T2cd30b();
 if ((image_data[0x895da9-0x402000]&8)!=0)
   T2cd30c();
}

extern void T48ca0(char *object);
#pragma pack(1)
struct Ent30 {
 void *head;
 char pad[26];
};
#pragma pack()
void TableOp48c(char *object)
{
 unsigned char b=object[0x2b];
 void *e=((Ent30 *)&image_data[0x5a7848-0x402000])[b].head;
 *(int *)((char *)e+8)+=1;
 T48ca0(object);
}
