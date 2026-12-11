#pragma pack(1)
struct ObjE9s {
 char pad[0xc];
 int fc;
 char pad2[0x43];
 int f53;
 int f57;
};
#pragma pack()
extern void TE9a(void *,int *);
extern void TE9b(void *,int *);
void OpE9D80(ObjE9s *obj,int *p)
{
 int tmp=*p;
 TE9a(obj,&tmp);
 TE9b(obj,&tmp);
 obj->f57=obj->f53;
 int fl=obj->fc;
 fl|=0x1000;
 obj->fc=fl;
 fl&=0xffffff7f;
 obj->fc=fl;
}
