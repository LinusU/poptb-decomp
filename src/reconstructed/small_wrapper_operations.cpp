extern unsigned char image_data[];

extern void T146f10(void *a, void *b);
void Fwd2Args146(void *a, void *b)
{
 T146f10(a,b);
}

extern void T14e6a0(void *a, void *b);
void Fwd2Args14e(void *x, void *a, void *b)
{
 T14e6a0(a,b);
}

extern void T1617b0(int mode, int scale);
void Cfg1617()
{
 T1617b0(0x10000,0x30000);
}

extern void T14df80(void *a);
void __stdcall FwdArg14d(void *a)
{
 T14df80(a);
}

extern void T102080(void *a);
void FwdArg102(void *a)
{
 T102080(a);
}

extern void TC910(void *config);
void CfgC910()
{
 TC910((void *)&image_data[0x5a65f0-0x402000]);
}

extern void T7e4f0(void *config);
void Cfg7e4f0()
{
 T7e4f0((void *)&image_data[0x985a80-0x402000]);
}

extern void T126980(void *config);
void Cfg126980()
{
 T126980((void *)&image_data[0x526990-0x402000]);
}

extern void T12be70(void *config);
void Cfg12be70()
{
 T12be70((void *)&image_data[0x52be80-0x402000]);
}

void InvokeIndirect167()
{
 void *obj=*(void **)&image_data[0xd0797c-0x402000];
 void (__stdcall *fn)(void *)=*(void (__stdcall **)(void *))&image_data[0xd0c608-0x402000];
 fn(obj);
}

extern void Tb26b0();
void CallAndClearB26()
{
 Tb26b0();
 *(int *)&image_data[0x895da8-0x402000]&=~0x10;
}
