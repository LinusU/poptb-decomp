#pragma pack(push, 1)
struct LargeDataObject {
    unsigned char observed_prefix[0xbc];
    unsigned long data[0x440];
    void ClearData();
};
#pragma pack(pop)

void LargeDataObject::ClearData()
{
    long index;

    for(index=0;index<0x440;index++)data[index]=0;
}
