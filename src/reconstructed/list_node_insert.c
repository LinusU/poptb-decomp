#pragma pack(push, 1)
struct DoublyLinkedListNode {
    unsigned char observed_prefix[0x14];
    DoublyLinkedListNode *next_14;
    DoublyLinkedListNode *previous_18;

    void Insert(DoublyLinkedListNode *node);
};
#pragma pack(pop)

void DoublyLinkedListNode::Insert(DoublyLinkedListNode *node)
{
    if (next_14) {
        node->previous_18 = this;
        node->next_14 = next_14;
        next_14 = node;
        node->next_14->previous_18 = node;
    }
}
