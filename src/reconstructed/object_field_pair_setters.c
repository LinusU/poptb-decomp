#pragma pack(push, 1)
class FieldPairObject {
public:
    void SetField34(unsigned long value);
    void SetField38(unsigned long value);

private:
    unsigned char observed_prefix[0x34];
    unsigned long field_34;
    unsigned long field_38;
};
#pragma pack(pop)

void FieldPairObject::SetField34(unsigned long value)
{
    field_34 = value;
}

void FieldPairObject::SetField38(unsigned long value)
{
    field_38 = value;
}
