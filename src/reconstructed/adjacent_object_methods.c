#pragma pack(push, 1)
class AdjacentObject {
public:
    AdjacentObject *ReturnThis();
    AdjacentObject *InitializeQuad(unsigned long first, unsigned long second, unsigned long third, unsigned long fourth);
    void SetField84(unsigned long value);
    void SetField30(unsigned long value);
    void SetField00(unsigned long value);
    void SetField04(unsigned long value);
private:
    unsigned long field_00;
    unsigned long field_04;
    unsigned long field_08;
    unsigned long field_0c;
    unsigned char observed_gap[0x04];
    unsigned long flags_14;
    unsigned char observed_gap_18[0x18];
    unsigned long field_30;
    unsigned char observed_gap_34[0x50];
    unsigned long field_84;
};
#pragma pack(pop)
AdjacentObject *AdjacentObject::ReturnThis()
{
    return this;
}
AdjacentObject *AdjacentObject::InitializeQuad(unsigned long first, unsigned long second, unsigned long third, unsigned long fourth)
{
    field_00 = first;
    field_04 = second;
    field_08 = third;
    field_0c = fourth;
    return this;
}
void AdjacentObject::SetField84(unsigned long value){flags_14|=0x1000;field_84=value;}
void AdjacentObject::SetField30(unsigned long value){flags_14|=0x2;field_30=value;}
void AdjacentObject::SetField00(unsigned long value){flags_14|=0x80;field_00=value;}
void AdjacentObject::SetField04(unsigned long value){flags_14|=0x8;field_04=value;}
