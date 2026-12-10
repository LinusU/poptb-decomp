extern unsigned char image_data[];
struct IndexedNode {
 unsigned char gap[8];
 IndexedNode *next;
};
void InvokeNodeOperation(IndexedNode *node);
int TraverseIndexedNodes(char index)
{
 IndexedNode *node=*(IndexedNode **)&image_data[0x89da4d-0x402000+index*3173];
 while(node) {
  InvokeNodeOperation(node);
  node=node->next;
 }
 return 0;
}
