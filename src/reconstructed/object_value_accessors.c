#pragma pack(push, 1)
struct ObjectWithValueFields {
    unsigned char observed_prefix[0x0c];
    unsigned long field_0c;
    unsigned long field_10;
    unsigned long field_14;

    unsigned long GetField0c();
    void SetField10(unsigned long value);
    unsigned long GetField10();
    unsigned long GetField14();
};
#pragma pack(pop)

unsigned long ObjectWithValueFields::GetField0c()
{
    return field_0c;
}

void ObjectWithValueFields::SetField10(unsigned long value)
{
    field_10 = value;
}

unsigned long ObjectWithValueFields::GetField10()
{
    return field_10;
}

unsigned long ObjectWithValueFields::GetField14()
{
    return field_14;
}
