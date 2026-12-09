#pragma pack(push,1)
struct ObjectListNode {
    unsigned char padding[8];
    struct ObjectListNode *next;
    unsigned char padding2[0x1f];
    unsigned char key;
};
struct ObjectListOwner {
    unsigned char padding[0x885];
    struct ObjectListNode *head;
};
#pragma pack(pop)

struct ObjectListNode *FindObjectListByte(struct ObjectListOwner *owner,unsigned long key)
{
    struct ObjectListNode *result=0;
    struct ObjectListNode *node;
    for(node=owner->head;node&&!result;node=node->next) {
        if(node->key==key)result=node;
    }
    return result;
}
