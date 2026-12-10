#pragma pack(1)
struct ResetObject{char data[0x14];unsigned long flags14;char pad18[0x6d];unsigned short word85;};
#pragma pack()
void ResetObjectHelper(void *object);
void ResetObjectFlags(ResetObject *object,void *value)
{
 ResetObjectHelper(value);
 object->word85=0;
 object->flags14&=~0x20;
}
