#pragma pack(push, 1)
typedef struct ObjectListByteNode {
    unsigned char observed_prefix[0x08];
    struct ObjectListByteNode *next_08;
    unsigned char observed_gap_0c[0x08];
    unsigned long flags_14;
    unsigned char observed_gap_18[0x67];
    unsigned char byte_7f;
    unsigned char observed_gap_80[0x2f];
    unsigned char byte_af;
} ObjectListByteNode;

typedef struct ObjectWithByteListHead {
    unsigned char observed_prefix[0x881];
    ObjectListByteNode *node_881;
} ObjectWithByteListHead;
#pragma pack(pop)

void ResetObjectListBytes(ObjectWithByteListHead *object, long value)
{
    ObjectListByteNode *node;

    for (node = object->node_881; node; node = node->next_08) {
        if (node->byte_af == value) {
            node->byte_af = 0;
            node->byte_7f &= 0xfe;
            node->flags_14 &= 0xffffdfff;
        }
    }
}
