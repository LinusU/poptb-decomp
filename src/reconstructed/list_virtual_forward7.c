#pragma pack(push, 1)
struct DoublyLinkedListNode {
    virtual void Replace(DoublyLinkedListNode *node);
    virtual void SetPreviousLink(DoublyLinkedListNode *node);
    virtual void SetNextLink(DoublyLinkedListNode *node);
    virtual void ReleaseLink();
    virtual void VirtualSlot4();
    virtual void Insert(DoublyLinkedListNode *node);
    virtual void *VirtualSlot6(void *key);
    virtual void ForwardVirtualSlot7(void *value);

    unsigned char observed_prefix[0x10];
    DoublyLinkedListNode *next_14;
    DoublyLinkedListNode *previous_18;
};
#pragma pack(pop)

void DoublyLinkedListNode::ForwardVirtualSlot7(void *value)
{
    if (next_14)
        next_14->ForwardVirtualSlot7(value);
}
