typedef int (__stdcall *M129)(void *);
struct Obj129910 {
 char pad[0x4c];
 void *f4c;
};
int Test129910(Obj129910 *obj)
{
 M129 *vt=*(M129 **)obj->f4c;
 if (vt[24](obj->f4c)==0x887601c2) {
   vt=*(M129 **)obj->f4c;
   if (vt[27](obj->f4c)!=0)
     return 0;
 }
 return 1;
}
