#pragma pack(push, 1)
typedef struct ObjectListNode {
    unsigned char observed_prefix[0x08];
    struct ObjectListNode *next_08;
    unsigned char observed_gap_0c[0x20];
    unsigned char byte_2c;
} ObjectListNode;

typedef struct ObjectWithListHead {
    unsigned char observed_prefix[0x881];
    ObjectListNode *node_881;
} ObjectWithListHead;
#pragma pack(pop)

int CountObjectListBytes(ObjectWithListHead *object)
{
    int count = 0;
    ObjectListNode *node;

    for (node = object->node_881; node; node = node->next_08) {
        if (node->byte_2c == 0x17)
            ++count;
    }
    return count;
}
