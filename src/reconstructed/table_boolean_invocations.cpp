struct TableObject;
typedef long (__stdcall *UnaryMethod)(TableObject *);
typedef long (__stdcall *QuadMethod)(TableObject *,long,long,long);
#pragma pack(1)
struct UnaryTable { void *slots[0x12]; UnaryMethod method48; };
struct QuadTable { void *slots[0xc]; QuadMethod method30; };
struct TableObject { void *table; };
struct OuterObject { void *vtable; TableObject *field4; };
#pragma pack()
long __fastcall InvokeTableQuadBoolean(OuterObject *object)
{
 TableObject *inner=object->field4;
 return ((QuadTable *)inner->table)->method30(inner,0,0,1)?-1:0;
}
long __fastcall InvokeTableUnaryBoolean(OuterObject *object)
{
 TableObject *inner=object->field4;
 return ((UnaryTable *)inner->table)->method48(inner)?-1:0;
}
