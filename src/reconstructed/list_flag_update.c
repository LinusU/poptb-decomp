#pragma pack(push,1)
struct FlagNode {
    unsigned char padding[8];
    struct FlagNode *next;
    unsigned char padding2[0x6e];
    unsigned char flags;
};
struct FlagListOwner {
    unsigned char padding[0x881];
    struct FlagNode *first;
};
#pragma pack(pop)
void UpdateListFlagBits(struct FlagListOwner *owner)
{
    struct FlagNode *node=owner->first;
    while(node) {
        if(node->flags&0x80)node->flags|=1;
        else node->flags&=0xfe;
        node=node->next;
    }
}
