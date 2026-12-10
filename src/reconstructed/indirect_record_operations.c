typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define DW(address) (*(unsigned long *)(dta_58f150+((address)-0x58f150)))
typedef long (__stdcall *Indirect1)(void *);
#define FP1(address) (*(Indirect1 *)(dta_58f150+((address)-0x58f150)))
#pragma pack(1)
struct Object30 { BYTE padding[0x30]; void *field30; };
struct Object28 { BYTE padding[0x28]; unsigned long field28; };
struct Record45x {
 BYTE padding1f[0x1f];
 BYTE field1f;
 BYTE padding20[0xe];
};
#pragma pack()
#define RECORDS45X ((struct Record45x *)(dta_58f150+(0x683b92-0x58f150)))
long __fastcall InvokeObject30A(struct Object30 *object)
{
 return FP1(0xd0c6f0)(object->field30);
}
long __fastcall InvokeObject30B(struct Object30 *object)
{
 return FP1(0xd0c680)(object->field30);
}
long InvokeIndirectValue(void *value)
{
 return FP1(0xd0c6e0)(value);
}
void StoreGlobalInField28(struct Object28 *object)
{
 object->field28=DW(0x5d54cc);
}
void StoreField28InGlobal(struct Object28 *object)
{
 DW(0x5d54cc)=object->field28;
}
void StoreIncrementedRecordByte(signed char index,BYTE value)
{
 long offset=index*5;
 offset+=offset*8;
 ((BYTE *)RECORDS45X)[offset+0x1f]=value+1;
}
