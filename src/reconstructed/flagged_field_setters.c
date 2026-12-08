#pragma pack(push, 1)
class FlaggedFieldObject {
public:
    void SetField20(unsigned long value);
    void SetField24(unsigned long value);
    void SetField88(unsigned long value);
    void SetField8c(unsigned long value);
    void SetField80(unsigned long value);
private:
    unsigned char observed_prefix[0x14];
    unsigned long flags_14;
    unsigned char observed_gap[0x08];
    unsigned long field_20;
    unsigned long field_24;
    unsigned char observed_gap_28[0x58];
    unsigned long field_80;
    unsigned char observed_gap_84[0x04];
    unsigned long field_88;
    unsigned long field_8c;
};
#pragma pack(pop)
void FlaggedFieldObject::SetField20(unsigned long value){flags_14|=0x2000;field_20=value;}
void FlaggedFieldObject::SetField24(unsigned long value){flags_14|=0x8000;field_24=value;}
void FlaggedFieldObject::SetField88(unsigned long value){flags_14|=0x800;field_88=value;}
void FlaggedFieldObject::SetField8c(unsigned long value){flags_14|=0x10000;field_8c=value;}
void FlaggedFieldObject::SetField80(unsigned long value){flags_14|=0x40;field_80=value;}
