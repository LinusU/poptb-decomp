#pragma pack(push, 1)
struct FlaggedByteObject {
    unsigned char observed_gap[0x35];
struct Flags35 {
        unsigned short low:10;
        unsigned short bit_0400:1;
        unsigned short bit_0800:1;
        unsigned short rest:4;
    } flags_35;
    unsigned char observed_gap_37[0x39];
    unsigned char byte_70;
};
struct ByteNode {
    unsigned char observed_zero;
    unsigned char byte_01;
    unsigned char observed_gap[2];
    ByteNode *next_04;
};
class ByteListTable {
public:
    unsigned char FindByteInObjectLists(unsigned char needle);
private:
    ByteNode *heads[0xdd];
};
struct HighBitNode {
    unsigned char observed_gap[8];
    HighBitNode *next_08;
    unsigned char observed_gap_0c[0x6e];
    unsigned char byte_7a;
};
struct HighBitObject {
    unsigned char observed_gap[0x881];
    HighBitNode *head_881;
};
#pragma pack(pop)
void SetObjectByteAndFlags(FlaggedByteObject *object, unsigned char value)
{
    object->byte_70 = value;
    object->flags_35.bit_0400 = 1;
    object->flags_35.bit_0800 = 1;
    object->byte_70 = value;
}
unsigned char ByteListTable::FindByteInObjectLists(unsigned char needle)
{
    int index = 0;
    ByteNode **head = heads;
    for (;;) {
        ByteNode *node = *head;
        while (node != 0) {
            if (node->byte_01 == needle) {
                return index;
            }
            node = node->next_04;
        }
        ++head;
        ++index;
        if (index >= 0xdd) {
            break;
        }
    }
    return 0;
}
int CountHighBitListBytes(HighBitObject *object)
{
    int count = 0;
    HighBitNode *node = object->head_881;
    while (node != 0) {
        if ((node->byte_7a & 0x80) != 0) {
            ++count;
        }
        node = node->next_08;
    }
    return count;
}
