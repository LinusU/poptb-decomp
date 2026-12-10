typedef unsigned char BYTE;
extern BYTE dta_58f150[];
struct ApplyNode{ApplyNode *next;char data[4];unsigned long value;};
#define ApplyListHead *(ApplyNode **)(dta_58f150+(0x89ce6d-0x58f150))
void ApplyNodeValue(ApplyNode *node,void *value);
void ApplyToLinkedNodes(void *value)
{
 ApplyNode *node=ApplyListHead;
 while(node!=0) {
  ApplyNodeValue(node,value);
  node=node->next;
 }
}
