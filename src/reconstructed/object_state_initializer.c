#pragma pack(push, 1)
struct ObjectWithStateFields {
    unsigned char observed_prefix[0x04];
    unsigned long field_04;
    unsigned char observed_middle[0x08];
    unsigned long field_10;

    void InitializeState();
};
#pragma pack(pop)

void ObjectWithStateFields::InitializeState()
{
    field_10 = 0;
    field_04 = 1;
}
