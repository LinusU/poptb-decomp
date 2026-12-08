#pragma pack(push, 1)
struct ObjectWithField4c {
    unsigned char observed_prefix[0x4c];
    unsigned long field_4c;

    void ResetField4c();
};
#pragma pack(pop)

void ObjectWithField4c::ResetField4c()
{
    field_4c = 0;
}
