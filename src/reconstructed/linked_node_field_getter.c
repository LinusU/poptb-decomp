class LinkFieldObject {unsigned char gap[0xc];public:long link;long GetLinkField();};
struct LinkNode {unsigned char gap[0x1c];long value;};
long LinkFieldObject::GetLinkField()
{
 LinkNode *node=(LinkNode *)link;
 if(node==0)return 0;
 return node->value;
}
