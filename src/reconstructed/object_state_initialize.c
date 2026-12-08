#pragma pack(push, 1)
class InitializableObject {
public:
    InitializableObject *InitializeState();

private:
    unsigned short word_00;
    unsigned char observed_gap_02[0x02];
    unsigned long field_04;
    unsigned char observed_gap_08[0x08];
    unsigned long field_10;
    unsigned long field_14;
    unsigned char observed_gap_18[0x04];
    unsigned long field_1c;
    unsigned long field_20;
};
#pragma pack(pop)

InitializableObject *InitializableObject::InitializeState()
{
    word_00 = 0;
    field_10 = 0;
    field_14 = 0;
    field_04 = 0;
    field_20 = 0;
    field_1c = 0;
    return this;
}
