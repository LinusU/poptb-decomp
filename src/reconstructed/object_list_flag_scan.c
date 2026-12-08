#pragma pack(push, 1)
typedef struct ObjectListFlagNode {
    unsigned char observed_prefix[0x08];
    struct ObjectListFlagNode *next_08;
    unsigned char observed_middle[0x04];
    unsigned long flags_10;
} ObjectListFlagNode;

typedef struct ObjectWithFlagList {
    unsigned char observed_prefix[0x881];
    ObjectListFlagNode *node_881;
} ObjectWithFlagList;
#pragma pack(pop)

ObjectListFlagNode *FindObjectListFlag(ObjectWithFlagList *object)
{
    ObjectListFlagNode *node;

    for (node = object->node_881; node; node = node->next_08) {
        if (node->flags_10 & 0x40000)
            return node;
    }
    return 0;
}
