#pragma pack(push, 1)
struct ObjectWithCopyFields {
    unsigned char observed_prefix[0x18];
    unsigned long field_18;
    unsigned long field_1c;

    void CopyFields(unsigned long *first, unsigned long *second);
};
#pragma pack(pop)

void ObjectWithCopyFields::CopyFields(unsigned long *first, unsigned long *second)
{
    *first = field_18;
    *second = field_1c;
}
