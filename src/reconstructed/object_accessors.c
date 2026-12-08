#pragma pack(push, 1)
struct ObjectA2Af {
    unsigned char observed_gap[0xa2];
    unsigned char byte_a2;
    unsigned char observed_gap_a3[0x0c];
    unsigned char byte_af;
};
struct Object89d {
    unsigned char observed_gap[0x89d];
    unsigned long field_89d;
};
struct Object27 {
    unsigned char observed_gap[0x27];
    unsigned char byte_27;
};
struct Object7f {
    unsigned char observed_gap[0x7f];
    unsigned char byte_7f;
};
struct Object5b2 {
    unsigned char observed_gap[0x5b2];
    unsigned char byte_5b2;
};
struct Object596 {
    unsigned char observed_gap[0x596];
    unsigned long flags_596;
    unsigned char observed_gap_59a[0x1d];
    unsigned char byte_5b7;
    unsigned char byte_5b8;
};
struct Object14 {
    unsigned char observed_gap[0x14];
    unsigned long field_14;
};
#pragma pack(pop)
int GetObjectByteAf(ObjectA2Af *object){return object->byte_af;}
int GetObjectByteA2(ObjectA2Af *object){return object->byte_a2;}
void SetObjectByteA2(ObjectA2Af *object,unsigned char value){object->byte_a2=value;}
unsigned long GetObjectDword89d(Object89d *object){return object->field_89d;}
int GetSecondObjectByte27(unsigned long unused,Object27 *object){(void)unused;return object->byte_27;}
int GetObjectByte7fBit1(Object7f *object){return object->byte_7f&1;}
void SetObjectByte5b2(Object5b2 *object,unsigned char value){object->byte_5b2=value;}
unsigned long GetObjectFlag20(Object596 *object){return object->flags_596&0x20;}
unsigned long GetObjectFlag10(Object596 *object){return object->flags_596&0x10;}
void ClearObjectFlag10(Object596 *object){object->flags_596&=~0x10UL;}
void SetObjectFlag10AndByte5b7(Object596 *object,unsigned char value){object->flags_596|=0x10;object->byte_5b7=value;}
void SetObjectByte5b8(Object596 *object,unsigned char value){object->byte_5b8=value;}
unsigned long GetObjectField14Bit1(Object14 *object){return object->field_14&1;}
int GetObjectByteAfDuplicate(ObjectA2Af *object){return object->byte_af;}
