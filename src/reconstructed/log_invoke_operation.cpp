extern unsigned char image_data[];
#define G32(a) (*(int *)&image_data[(a)-0x402000])
#define GSTR(a) ((char *)&image_data[(a)-0x402000])
struct Vt28780 {
 void *slots[0x78/4];
 void *fn30;
};
struct Obj28780 {
 Vt28780 *vt;
};
struct Root28780 {
 char pad[0x648];
 Obj28780 *member;
};
typedef void (__stdcall *LogFn)(Obj28780 *self, int a, int b, char *s1, int v, char *s2, int p1, int e);
void LogInvoke28780(int param)
{
 if (G32(0x59c28c)==0)
   return;
 if (param==0)
   return;
 Obj28780 *obj=(*(Root28780 **)&image_data[0xafc2f4-0x402000])->member;
 ((LogFn)obj->vt->fn30)(obj,4,3,GSTR(0x6712d8),G32(0x59c28c),GSTR(0x65adc8),param,8);
}
