#pragma pack(push, 1)
struct DoublyLinkedListNode {
    virtual void Replace(DoublyLinkedListNode *node);
    virtual void SetPreviousLink(DoublyLinkedListNode *node);
    unsigned char observed_prefix[0x10];
    DoublyLinkedListNode *next_14;
    DoublyLinkedListNode *previous_18;
};
#pragma pack(pop)

void DoublyLinkedListNode::SetPreviousLink(DoublyLinkedListNode *node)
{
    previous_18 = node;
}
