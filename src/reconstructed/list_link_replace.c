#pragma pack(push, 1)
struct DoublyLinkedListNode {
    virtual void Replace(DoublyLinkedListNode *node);
    virtual void SetPreviousLink(DoublyLinkedListNode *node);
    virtual void VirtualSlot2();
    virtual void ReleaseLink();

    unsigned char observed_prefix[0x10];
    DoublyLinkedListNode *next_14;
    DoublyLinkedListNode *previous_18;
};
#pragma pack(pop)

void DoublyLinkedListNode::Replace(DoublyLinkedListNode *node)
{
    if (next_14)
        next_14->ReleaseLink();
    next_14 = node;
    node->SetPreviousLink(this);
}
