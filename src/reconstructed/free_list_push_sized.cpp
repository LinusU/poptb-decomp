extern unsigned char image_data[];
struct SizedListNode {
 SizedListNode *previous;
 SizedListNode *next;
 unsigned char gap[0x1c];
 unsigned short size;
};
void PushSizedFreeListNode(SizedListNode *node)
{
 if(node->previous)
  node->previous->next=node->next;
 else
  *(SizedListNode **)&image_data[0x890328-0x402000]=node->next;
 SizedListNode **link=&node->next;
 if(*link)
  (*link)->previous=node->previous;
 node->previous=0;
 if(node->size>=0x280) {
  *link=*(SizedListNode **)&image_data[0x89031c-0x402000];
  *(SizedListNode **)&image_data[0x89031c-0x402000]=node;
 } else {
  *link=*(SizedListNode **)&image_data[0x890320-0x402000];
  *(SizedListNode **)&image_data[0x890320-0x402000]=node;
 }
 if(*link)
  (*link)->previous=node;
}
