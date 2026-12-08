#pragma pack(push, 1)
struct ObjectWithFieldPair {
    unsigned char observed_prefix[0x20];
    unsigned long field_20;
    unsigned long field_24;

    void SetFieldPair(unsigned long first, unsigned long second);
};
#pragma pack(pop)

void ObjectWithFieldPair::SetFieldPair(unsigned long first, unsigned long second)
{
    field_20 = first;
    field_24 = second;
}
