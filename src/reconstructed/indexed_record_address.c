struct IndexedRecordContainer {
    void *base;
    void *IndexedRecord(long index);
};

void *IndexedRecordContainer::IndexedRecord(long index)
{
    return (void *)((long)base+index*148);
}
