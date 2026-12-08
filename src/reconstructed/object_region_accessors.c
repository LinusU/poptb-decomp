#pragma pack(push, 1)
struct ObjectWithRegionFields {
    unsigned char observed_prefix[0x04];
    unsigned long field_04;
    unsigned char observed_middle[0x2c];
    unsigned long field_34;
    unsigned long field_38;
    unsigned long field_3c;
    unsigned short field_40;
    unsigned char field_42;
    unsigned char field_43;

    unsigned long GetField38();
    unsigned long GetField34();
    unsigned long GetField3c();
    unsigned short GetField40();
    unsigned char GetField42();
    unsigned char GetField43();
    void SetField04(unsigned long value);
};
#pragma pack(pop)

unsigned long ObjectWithRegionFields::GetField38()
{
    return field_38;
}

unsigned long ObjectWithRegionFields::GetField34()
{
    return field_34;
}

unsigned long ObjectWithRegionFields::GetField3c()
{
    return field_3c;
}

unsigned short ObjectWithRegionFields::GetField40()
{
    return field_40;
}

unsigned char ObjectWithRegionFields::GetField42()
{
    return field_42;
}

unsigned char ObjectWithRegionFields::GetField43()
{
    return field_43;
}

void ObjectWithRegionFields::SetField04(unsigned long value)
{
    field_04 = value;
}
