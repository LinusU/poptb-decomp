#pragma pack(push,1)
struct Object596Only{unsigned char gap[0x596];unsigned long flags;};
struct Object42{unsigned char gap[0x42];unsigned short word_42;};
class Object60{public:void SetObjectField60(unsigned long);private:unsigned char gap[0x60];unsigned long field_60;};
struct Object89{unsigned char gap[0xc];unsigned long flags_0c;unsigned char gap2[0x79];unsigned short word_89;unsigned char gap3[0x12];unsigned short word_9d;};
struct Object7fOnly{unsigned char gap[0x7f];unsigned char byte_7f;};
#pragma pack(pop)
unsigned long GetObjectFlag40000(Object596Only*o){return o->flags&0x40000;}
unsigned long GetObjectFlag20000(Object596Only*o){return o->flags&0x20000;}
void SetSecondObjectWord42(unsigned long unused,Object42*o,unsigned long v){(void)unused;o->word_42=v;}
void Object60::SetObjectField60(unsigned long v){field_60=v;}
void ResetObjectWordsAndSetFlag(Object89*o){o->word_9d=0;o->flags_0c|=0x10;o->word_89=0;}
void ResetObjectWords(Object89*o){o->word_9d=0;o->word_89=0;}
int GetObjectByte7fBit2(Object7fOnly*o){return o->byte_7f&2;}
