typedef unsigned char BYTE;
typedef unsigned long DWORD;
extern BYTE dta_58f150[];
#define DW(address) *(long *)(dta_58f150+((address)-0x58f150))
#pragma pack(1)
struct LinkedNode{BYTE data[4];LinkedNode *next;BYTE rest[0x22];BYTE mode;BYTE pad2b[0x67];DWORD bits92;};
struct ShiftObject{BYTE data[0xc22];BYTE shift;};
#pragma pack()
void ClearLinkedLowBits(ShiftObject *object)
{
 LinkedNode *node=(LinkedNode *)DW(0x890324);
 while(node!=0) {
  if(node->mode==4)node->bits92&=~(1<<(object->shift+3));
  node=node->next;
 }
}
void ClearLinkedHighBits(ShiftObject *object)
{
 LinkedNode *node=(LinkedNode *)DW(0x890324);
 while(node!=0) {
  if(node->mode==4)node->bits92&=~(1<<(object->shift+10));
  node=node->next;
 }
}
