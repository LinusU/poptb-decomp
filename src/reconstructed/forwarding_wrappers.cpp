extern void TargetForwardMemberA(void *);
extern void TargetForwardMemberB(void *);
extern void TargetForwardMemberC(void *);
extern void __stdcall TargetForwardStackA(int);
extern void __stdcall TargetForwardStackB(int);
extern void __stdcall TargetForwardStackC(int);

void __fastcall ForwardMemberValueA(void *object)
{
 TargetForwardMemberA(*(void **)((char *)object+0x10));
}

void __fastcall ForwardMemberValueB(void *object)
{
 TargetForwardMemberB(*(void **)((char *)object+0x10));
}

void __fastcall ForwardMemberValueC(void *object)
{
 TargetForwardMemberC(*(void **)((char *)object+0x10));
}

void __stdcall ForwardStackValueA(int value)
{
 TargetForwardStackA(value);
}

void __stdcall ForwardStackValueB(int value)
{
 TargetForwardStackB(value);
}

void __stdcall ForwardStackValueC(int value)
{
 TargetForwardStackC(value);
}
