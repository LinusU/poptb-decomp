struct Obj127 {
 int f0;
 int f4;
 int f8;
 void Clear();
};
extern void T127320(int a);
void Obj127::Clear()
{
 if (f4!=0) {
   T127320(f4);
   f4=0;
   f8=0;
 }
 f8=0;
}

struct Obj637 {
 short w0;
 short w2;
 short w4;
};
extern int T63750(short a, short b);
void Clamp63750(Obj637 *obj)
{
 int r=T63750(obj->w0,obj->w2);
 int v=(short)r;
 int w4=obj->w4;
 if (w4<v)
   obj->w4=(short)v;
}
