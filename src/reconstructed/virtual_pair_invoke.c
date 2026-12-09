typedef long LONG;
typedef long (*Method0)(void);
typedef long (__fastcall *Method1)(long object,long abi_unused,long value);

long __fastcall InvokeVirtualPair(LONG object,LONG unused,long value)
{
    *(LONG *)(object+4)=0;
    object=(*(Method0 *)(*(LONG *)object+0x60))();
    return (*(Method1 *)(*(LONG *)object+0x2c))(object,value,value);
}
