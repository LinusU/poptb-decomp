extern unsigned char image_data[];
struct ListNode {
 ListNode *previous;
 ListNode *next;
};
void PushFreeListNode(ListNode *node)
{
 if(node->previous)
  node->previous->next=node->next;
 else
  *(ListNode **)&image_data[0x890324-0x402000]=node->next;
 ListNode **link=&node->next;
 if(*link)
  (*link)->previous=node->previous;
 node->previous=0;
 *link=*(ListNode **)&image_data[0x890328-0x402000];
 *(ListNode **)&image_data[0x890328-0x402000]=node;
 if(*link)
  (*link)->previous=node;
}
