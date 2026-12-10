typedef unsigned char BYTE;typedef unsigned short WORD;
extern BYTE dta_58f150[];
#define DW(address) *(long *)(dta_58f150+((address)-0x58f150))
#pragma pack(1)
struct SumNode{BYTE data[8];SumNode *next;BYTE rest[0x1f];BYTE index2b;BYTE pad[0x6c];WORD value98;};
struct SumObject{BYTE data[0x885];SumNode *head;};
#pragma pack()
long SumLinkedWords(SumObject *object)
{
 SumNode *node=object->head;
 long total=0;
 while(node!=0) {
  long index=node->index2b;
  if(DW(0x5a7270+4*(index+2*(index+8*index)))&1)total+=node->value98;
  node=node->next;
 }
 return total;
}
