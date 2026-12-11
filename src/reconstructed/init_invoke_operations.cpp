extern unsigned char image_data[];
#define G32(a) (*(int *)&image_data[(a)-0x402000])
extern int T31e60(int a);
void Init31e60()
{
 G32(0x683b78)=0x2800;
 G32(0x683b7c)=0xccc;
 G32(0x683b80)=0x10000;
 int r=T31e60(0xccc);
 if (r&1)
   G32(0x683b7c)+=0x66;
}

extern void T35730(void *obj, unsigned char flags, int a, int b, unsigned short c, int z);
struct Obj357 {
 char pad[0x8bf];
 char mode;
 unsigned char count;
};
void Invoke35730(Obj357 *obj, int a, int b, unsigned short c)
{
 T35730(obj,obj->count,a,b,c,0);
 char m=obj->mode;
 if (m<=7) {
   m++;
   obj->count++;
   obj->mode=m;
 }
}

struct Obj306 {
 char data[1];
 int Method306(int a, int b, int c);
};
int Call306a0(int p1, int p2, int p3)
{
 Obj306 local;
 int r=local.Method306(p2,p1,p3);
 return (r==-1) ? -1 : 0;
}
