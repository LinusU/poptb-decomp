#pragma pack(1)
struct ElevationObject{char data[0x10];unsigned long flags10;char pad14[0x29];unsigned short word3d;unsigned short word3f;unsigned short word41;};
#pragma pack()
short SampleTerrainHeight(short first,short second);
void UpdateElevation(ElevationObject *object)
{
 object->word41=SampleTerrainHeight(object->word3d,object->word3f);
 object->flags10&=~0x400;
}
