extern unsigned char image_data[];

extern void T5d8b0(void *object);
void ForwardGlobal5d()
{
 T5d8b0(*(void **)&image_data[0x749ec0-0x402000]);
}

extern void T14dfd0(void *a, void *b, void *c, void *d);
void __stdcall Fwd4ArgsD0(void *a, void *b, void *c, void *d)
{
 T14dfd0(a,b,c,d);
}

extern void T2cea0a();
extern void T2cea0b();
void CopyPairGlobals()
{
 T2cea0a();
 T2cea0b();
 *(void **)&image_data[0x5fc9e0-0x402000]=*(void **)&image_data[0x749df4-0x402000];
 *(void **)&image_data[0x5fc9e4-0x402000]=*(void **)&image_data[0x749df8-0x402000];
}

extern void T39550(void *object);
struct Obj395 {
 char pad[0x76];
 unsigned short word76;
};
char TestClearForward(void *object)
{
 unsigned short flags=((Obj395 *)object)->word76;
 if ((flags&0x10)!=0) {
   ((Obj395 *)object)->word76=flags&~0x10;
   T39550(object);
 }
 return 0;
}
