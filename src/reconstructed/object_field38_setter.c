#pragma pack(push, 1)
struct ObjectWithField38 {
    unsigned char observed_prefix[0x38];
    unsigned long field_38;

    void SetField38(unsigned long value);
};
#pragma pack(pop)

void ObjectWithField38::SetField38(unsigned long value)
{
    field_38 = value;
}
