typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define BB(address) *(BYTE *)(dta_58f150+((address)-0x58f150))
#define DW(address) *(unsigned long *)(dta_58f150+((address)-0x58f150))
#define MEML(address) *(unsigned long *)(dta_58f150+((address)-0x58f150))
typedef long (__stdcall *External1)(long);
#define FP1(address) (*(External1 *)(dta_58f150+((address)-0x58f150)))
#pragma pack(1)
struct Copy64 { unsigned long values[16]; };
struct Record108 { unsigned long values[27]; };
struct MethodObject;
typedef long (__stdcall *MethodPair)(MethodObject *,void *);
struct PairTable { void *slots[0x16]; MethodPair method58; };
struct MethodObject { PairTable *table; };
struct ShortRecord { unsigned char pad8[8]; unsigned long field8; unsigned char pad44[0x38]; unsigned long field44; BYTE field48; };
#pragma pack()
long InvokeIndexedExternal(long value)
{
 long high=((long)(value & ~0x18L))>>3;
 unsigned long low=(unsigned long)(value & 0x1f)*4;
 unsigned long stride=low+low*8;
 return FP1(0xd0c680)((long)(MEML(0xd0a890+high)+stride+0xc));
}
long InvokeIndexedExternal(long value)
{
 long high=((long)(value & ~0x18L))>>3;
 unsigned long low=(unsigned long)(value & 0x1f)*4;
 unsigned long stride=low+low*8;
 return FP1(0xd0c680)((long)(MEML(0xd0a890+high)+stride+0xc));
}
void __stdcall InitializeRecord108(Record108 *record,MethodObject *object)
{
 long index;
 for(index=0;index<27;index++) record->values[index]=0;
 record->values[0]=0x6c;
 object->table->method58(object,record);
}
