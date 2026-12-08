#pragma pack(push, 1)
struct DoublyLinkedListNode {
    virtual void Replace(DoublyLinkedListNode *node);
    virtual void SetPreviousLink(DoublyLinkedListNode *node);
    virtual void SetNextLink(DoublyLinkedListNode *node);
    virtual void ReleaseLink();
    virtual void VirtualSlot4();
    virtual void Insert(DoublyLinkedListNode *node);
    virtual DoublyLinkedListNode *FindByKey(void *key);
    unsigned char observed_prefix[0x10];
    DoublyLinkedListNode *next_14;
    DoublyLinkedListNode *previous_18;
};
#pragma pack(pop)

DoublyLinkedListNode *DoublyLinkedListNode::FindByKey(void *key)
{
    if (*(void **)((char *)this + 4) == key)
        return this;
    if (next_14)
        return next_14->FindByKey(key);
    return 0;
}
