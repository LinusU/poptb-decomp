#pragma pack(push,1)
struct ScanNode {
    unsigned char prefix[0x10];
    unsigned long key;
};
struct ScanQuery {
    unsigned char prefix[0x10];
    unsigned long key;
};
struct ScanOwner {
    unsigned char prefix[4];
    struct ScanNode **nodes;
    struct ScanNode *FindNodeByKey(struct ScanQuery *query);
};
#pragma pack(pop)
struct ScanNode *ScanOwner::FindNodeByKey(struct ScanQuery *query)
{
    struct ScanNode **slot=nodes;
    struct ScanNode *node=0;
    unsigned long key;
    if(*slot) {
        key=query->key;
        do {
            node=*slot;
            if(node->key>=key)break;
            slot++;
        } while(*slot);
    }
    if(node&&node->key==8)node=0;
    return node;
}
