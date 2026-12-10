typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#pragma pack(1)
struct FlagNode{char data[8];FlagNode *next;unsigned long flags;};
struct ModeRecord{char data[0x881];FlagNode *head;char tail[0xc65-0x881-4];};
#pragma pack()
#define ModeTable (*(ModeRecord (*)[64])(dta_58f150+(0x89d1c8-0x58f150)))
void SetLinkedFlags(signed char index,unsigned long flags)
{
 FlagNode *node=ModeTable[index].head;
 while(node!=0) {
  node->flags|=flags;
  node=node->next;
 }
}
