struct ObjectDword8 {unsigned char gap[0x8];unsigned long field;};
struct ObjectDwordC {unsigned char gap[0xc];unsigned long field;};
struct ObjectDword10 {unsigned char gap[0x10];unsigned long field;};
struct ObjectDword14 {unsigned char gap[0x14];unsigned long field;};
struct ObjectDword18 {unsigned char gap[0x18];unsigned long field;};
struct ObjectDword24 {unsigned char gap[0x24];unsigned long field;};
struct ObjectDword62c {unsigned char gap[0x62c];unsigned long field;};
struct ObjectDword1214 {unsigned char gap[0x1214];unsigned long field;};

unsigned long __fastcall GetObjectDword24(struct ObjectDword24 *object){return object->field;}
unsigned long __fastcall GetObjectDword62c(struct ObjectDword62c *object){return object->field;}
unsigned long __fastcall GetObjectDword1214(struct ObjectDword1214 *object){return object->field;}
unsigned long __fastcall GetObjectDword18(struct ObjectDword18 *object){return object->field;}
unsigned long __fastcall GetObjectDword10(struct ObjectDword10 *object){return object->field;}
unsigned long __fastcall GetObjectDword10Duplicate(struct ObjectDword10 *object){return object->field;}
unsigned long __fastcall GetObjectDword14(struct ObjectDword14 *object){return object->field;}
unsigned long __fastcall GetObjectDword10SecondDuplicate(struct ObjectDword10 *object){return object->field;}
unsigned long __fastcall GetObjectDwordC(struct ObjectDwordC *object){return object->field;}
unsigned long __fastcall GetObjectDword8(struct ObjectDword8 *object){return object->field;}
unsigned long __fastcall GetObjectDword14Duplicate(struct ObjectDword14 *object){return object->field;}
unsigned long __fastcall GetObjectDwordCDuplicate(struct ObjectDwordC *object){return object->field;}

