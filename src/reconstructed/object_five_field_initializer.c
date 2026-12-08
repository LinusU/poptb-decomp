#pragma pack(push, 1)
struct ZeroedObjectFiveFields {
    unsigned char observed_prefix[0x20];
    unsigned long field_20;
    unsigned char observed_middle[0x08];
    unsigned long field_2c;
    unsigned long field_30;
    unsigned long field_34;
    unsigned char observed_later[0x18];
    unsigned long field_50;

    ZeroedObjectFiveFields();
};
#pragma pack(pop)

ZeroedObjectFiveFields::ZeroedObjectFiveFields()
{
    field_20 = 0;
    field_2c = 0;
    field_30 = 0;
    field_34 = 0;
    field_50 = 0;
}
