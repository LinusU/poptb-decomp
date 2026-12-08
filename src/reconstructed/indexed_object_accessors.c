#pragma pack(push, 1)
class IndexedItemSource {
public:
    unsigned long TakeNextItem();
    unsigned long TakePreviousItem();
private:
    unsigned long *items;
    unsigned long index;
    unsigned long limit;
};
#pragma pack(pop)
unsigned long IndexedItemSource::TakeNextItem()
{
    unsigned long next = index;
    if (limit > next) {
        ++next;
        unsigned long *values = items;
        index = next;
        return values[next];
    }
    return 0xffffffffUL;
}
unsigned long IndexedItemSource::TakePreviousItem()
{
    unsigned long previous = index;
    if (previous != 0) {
        --previous;
        unsigned long *values = items;
        index = previous;
        return values[previous];
    }
    return 0xffffffffUL;
}
void InitializeDwordGrid(unsigned long *fields)
{
    fields[0] = 0x4000;
    fields[3] = 0;
    fields[6] = 0;
    fields[1] = 0;
    fields[4] = 0x4000;
    fields[7] = 0;
    fields[2] = 0;
    fields[5] = 0;
    fields[8] = 0x4000;
}
