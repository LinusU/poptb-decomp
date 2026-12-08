#define OBJECT_FLAG596(object) (*(unsigned long *)((object)+0x596))
void SetObjectFlag596_40000(unsigned char *object){OBJECT_FLAG596(object)|=0x40000;}
void ClearObjectFlag596_40000(unsigned char *object){OBJECT_FLAG596(object)&=~0x40000;}
void SetObjectFlag596_20000(unsigned char *object){OBJECT_FLAG596(object)|=0x20000;}
void ClearObjectFlag596_20000(unsigned char *object){OBJECT_FLAG596(object)&=~0x20000;}
void SetObjectFlag596_2000(unsigned char *object){OBJECT_FLAG596(object)|=0x2000;}
void ClearObjectFlag596_2000(unsigned char *object){OBJECT_FLAG596(object)&=~0x2000;}
void SetObjectFlag596_4000(unsigned char *object){OBJECT_FLAG596(object)|=0x4000;}
void ClearObjectFlag596_4000(unsigned char *object){OBJECT_FLAG596(object)&=~0x4000;}
void SetObjectFlag596_8000(unsigned char *object){OBJECT_FLAG596(object)|=0x8000;}
void ClearObjectFlag596_8000(unsigned char *object){OBJECT_FLAG596(object)&=~0x8000;}
void ClearObjectFlag596_400(unsigned char *object){OBJECT_FLAG596(object)&=~0x400;}
void SetObjectFlag596_400(unsigned char *object){OBJECT_FLAG596(object)|=0x400;}
int TestObjectFlag596_400Clear(unsigned char *object){return (OBJECT_FLAG596(object)&0x400)==0;}
