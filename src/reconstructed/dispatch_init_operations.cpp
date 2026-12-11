extern unsigned char image_data[];
struct ObjB08 {
 void M(int,int,int,int);
};
void __stdcall OpB0840(int a,int b,int c,int d)
{
 ((ObjB08 *)*(int *)&image_data[0x98ed34-0x402000])->M(a,b,c,d);
}
struct Emb7c6 {
 void Op();
};
struct Obj7c6 {
 char pad[0x3c];
 Emb7c6 emb;
 char pad2[0x37];
 Obj7c6 *M();
};
Obj7c6 *Obj7c6::M()
{
 ((char *)this+0x37)[0]=0;
 ((char *)this+0x34)[0]=0;
 ((char *)this+0x35)[0]=0;
 ((char *)this+0x36)[0]=0;
 ((char *)this+0x38)[0]=0;
 emb.Op();
 *(int *)((char *)this+0x70)=0;
 return this;
}
