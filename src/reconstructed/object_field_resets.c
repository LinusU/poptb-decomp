#pragma pack(push, 1)
class ResettableObject {
public:
    void ResetField10();
    void ResetField30();
    void ResetField38();
private:
    unsigned char observed_prefix[0x10];
    unsigned long field_10;
    unsigned char observed_gap[0x1c];
    unsigned long field_30;
    unsigned char observed_gap_34[0x04];
    unsigned long field_38;
};
#pragma pack(pop)
void ResettableObject::ResetField10(){field_10=0;}
void ResettableObject::ResetField30(){field_30=0;}
void ResettableObject::ResetField38(){field_38=0;}
