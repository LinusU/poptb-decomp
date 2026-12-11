struct ObjF39 {
 char pad[0x2c];
 unsigned char marker;
 unsigned char mode;
 char pad2[0xa8-0x2e];
 unsigned char level;
};
int ValidateF39f0(ObjF39 *obj)
{
 if (obj->marker==0x21 && (obj->mode==3 || (obj->mode==2 && obj->level>4)))
   return 1;
 return 0;
}

typedef int (*FP14c)(void *o, int a, int b);
struct Obj14c {
 char pad[0x50];
 FP14c fp;
};
extern int T14c260(void *o, int a);
int Dispatch14c260(Obj14c *obj, int p2, int p3)
{
 if (obj->fp!=0)
   return obj->fp(obj,p2,p3);
 return T14c260(obj,0x5e1588);
}
