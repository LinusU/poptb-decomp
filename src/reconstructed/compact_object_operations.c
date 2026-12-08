#pragma pack(push,1)
struct Object7fFlag{unsigned char gap[0x7f];unsigned char byte_7f;};
struct Object76Flags{unsigned char gap[0x76];unsigned long flags_76;};
class Object5c{public:void ResetObjectField5c();private:unsigned char gap[0x5c];unsigned long field_5c;};
struct ObjectA1d{unsigned char gap[0xa1d];unsigned short word_a1d;};
struct Object53f{unsigned char gap[0x53f];unsigned char bytes[64];};
struct Object5a2{unsigned char gap[0x36a];unsigned short word_36a;unsigned char gap2[0x236];unsigned short word_5a2;unsigned char gap3[0x10];unsigned char byte_5b4;};
#pragma pack(pop)
void SetObjectByte7fBit1(Object7fFlag*o){o->byte_7f|=1;}
void SetObjectFlag76Bit1(Object76Flags*o){o->flags_76|=1;}
void SetObjectFlag76Bit2(Object76Flags*o){o->flags_76|=2;}
void Object5c::ResetObjectField5c(){field_5c=0;}
int GetObjectWordA1d(ObjectA1d*o){return o->word_a1d;}
unsigned long GetShiftedIndexedByte53f(Object53f*o,unsigned long index){return (unsigned long)o->bytes[index*4]<<6;}
unsigned short GetConditionalObjectWord(Object5a2*o){if(o->byte_5b4==0)return o->word_5a2;return o->word_36a;}
