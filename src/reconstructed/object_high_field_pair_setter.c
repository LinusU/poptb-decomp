#pragma pack(push, 1)
struct ObjectWithHighFieldPair {
    unsigned char observed_prefix[0xf8];
    unsigned long field_f8;
    unsigned long field_fc;

    void SetHighFieldPair(unsigned long first, unsigned long second);
};
#pragma pack(pop)

void ObjectWithHighFieldPair::SetHighFieldPair(unsigned long first, unsigned long second)
{
    field_f8 = first;
    field_fc = second;
}
