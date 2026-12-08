#pragma pack(push, 1)
struct Flag68Object {
    unsigned char observed_gap[0x68];
    unsigned long flags_68;
};
struct TwoWordObject {
    unsigned short word_00;
    unsigned short word_02;
    unsigned short word_04;
};
struct ThreeWordObject {
    unsigned char observed_gap[0x49];
    unsigned short word_49;
    unsigned short word_4b;
    unsigned short word_4d;
};
class PairObject {
public:
    PairObject *InitializeObjectPair();
private:
    unsigned long field_00;
    unsigned long field_04;
};
class ResetFieldObject {
public:
    void ResetObjectFields();
private:
    unsigned long observed_00;
    unsigned long field_04;
    unsigned long field_08;
    unsigned long field_0c;
    unsigned char observed_gap[0x28];
    unsigned long field_38;
    unsigned long field_3c;
    unsigned long field_40;
    unsigned long field_44;
    unsigned long field_48;
};
class InitializeFieldObject {
public:
    InitializeFieldObject *InitializeObjectFields();
private:
    unsigned long field_00;
    unsigned long field_04;
    unsigned long field_08;
    unsigned long field_0c;
    unsigned char observed_gap[0x10];
    unsigned long field_20;
    unsigned long field_24;
};
struct ByteAbObject {
    unsigned char observed_gap[0xab];
    unsigned char byte_ab;
};
#pragma pack(pop)
void SetObjectFlag400(Flag68Object *object){object->flags_68|=0x400;}
void SetObjectFlag1000(Flag68Object *object){object->flags_68|=0x1000;}
void SetObjectFlag4000(Flag68Object *object){object->flags_68|=0x4000;}
void ResetTwoObjectWords(TwoWordObject *object){object->word_04=0;object->word_00=0;}
void ResetThreeObjectWords(ThreeWordObject *object){object->word_49=0;object->word_4b=0;object->word_4d=0;}
PairObject *PairObject::InitializeObjectPair()
{
    PairObject *result = this;
    field_00 = 0;
    field_04 = 0;
    return result;
}
void ResetFieldObject::ResetObjectFields()
{
    field_04=0;field_08=0;field_3c=0;field_40=0;field_38=0;field_0c=0;field_44=0;field_48=0;
}
InitializeFieldObject *InitializeFieldObject::InitializeObjectFields()
{
    field_20=0;field_24=0;field_00=0;field_0c=0;field_04=0;field_08=0;return this;
}
void SetObjectByteAb(ByteAbObject *object){object->byte_ab=8;}
