#pragma pack(push,1)
class RangeObject {
public:
    unsigned long InitializeObjectRange(unsigned long first,unsigned long second);
private:
    unsigned char gap[0x10];
    unsigned long field_10;
    unsigned long field_14;
    unsigned long field_18;
};
#pragma pack(pop)
unsigned long RangeObject::InitializeObjectRange(unsigned long first,unsigned long second)
{
    field_10=first;field_18=second;field_14=0;return 0;
}
