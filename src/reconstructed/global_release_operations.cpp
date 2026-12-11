extern unsigned char image_data[];
#define G32(a) (*(int *)&image_data[(a)-0x402000])
struct Vt299 {
 void *slots[2];
 void *fn2;
};
struct Obj299 {
 Vt299 *vt;
};
extern void __fastcall T299d0(void *obj);
typedef void (__stdcall *RelFn)(Obj299 *self);
void Release299d0()
{
 T299d0((void *)&image_data[0x67ac18-0x402000]);
 if (G32(0x59c760)!=0) {
   Obj299 *obj=(Obj299 *)G32(0x59c760);
   ((RelFn)obj->vt->fn2)(obj);
   G32(0x59c760)=0;
 }
}
