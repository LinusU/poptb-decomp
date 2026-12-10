typedef unsigned char BYTE;
extern BYTE dta_58f150[];
struct ModeObject{
 virtual void Method0();
 virtual void Method1();
 virtual void Method2();
 virtual void Method3();
 virtual void Method4(long first,long second,long third);
};
struct ModeNode{ModeNode *next;char data[4];unsigned long value;};
#define GlobalObject *(ModeObject **)(dta_58f150+(0x89ce71-0x58f150))
#define ModeListHead *(ModeNode **)(dta_58f150+(0x89ce6d-0x58f150))
void InvokeGlobalMethodForNodes2(void)
{
 if(GlobalObject!=0) {
  ModeNode *node=ModeListHead;
  while(node!=0) {
   (GlobalObject)->Method4(node->value,1,2);
   node=node->next;
  }
 }
}
void InvokeGlobalMethodForNodes6(void)
{
 if(GlobalObject!=0) {
  ModeNode *node=ModeListHead;
  while(node!=0) {
   (GlobalObject)->Method4(node->value,2,6);
   node=node->next;
  }
 }
}
