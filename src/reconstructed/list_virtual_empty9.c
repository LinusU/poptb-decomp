#pragma pack(push, 1)
struct DoublyLinkedListNode {
    virtual void Replace(DoublyLinkedListNode *node);
    virtual void SetPreviousLink(DoublyLinkedListNode *node);
    virtual void SetNextLink(DoublyLinkedListNode *node);
    virtual void ReleaseLink();
    virtual void VirtualSlot4();
    virtual void Insert(DoublyLinkedListNode *node);
    virtual DoublyLinkedListNode *FindByKey(void *key);
    virtual void ForwardVirtualSlot7(void *value);
    virtual long VirtualConstantSlot8(void *first, void *second, void *third);
    virtual void VirtualEmptySlot9();
};
#pragma pack(pop)

void DoublyLinkedListNode::VirtualEmptySlot9()
{
}
