#pragma pack(push, 1)
struct ObjectWithLimitField {
    unsigned char observed_prefix[0x3c];
    unsigned long field_3c;

    void SetLimit(unsigned long value);
};
#pragma pack(pop)

void ObjectWithLimitField::SetLimit(unsigned long value)
{
    field_3c = value;
}
