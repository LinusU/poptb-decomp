typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#pragma pack(1)
struct Record45 {
 BYTE padding12[0x12];
 unsigned short field12;
 BYTE padding14[0xd];
 unsigned long flags21;
 BYTE padding25[8];
};
#pragma pack()
#define RECORDS45 ((struct Record45 *)(dta_58f150+(0x683b92-0x58f150)))
void SetRecord45Fields(signed char index,unsigned short value)
{
 struct Record45 *record=RECORDS45+index;
 record->flags21 |= 0x10;
 record->field12=value;
}
