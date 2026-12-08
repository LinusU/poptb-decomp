#pragma pack(push, 1)
struct ObjectWithField10 {
    unsigned char observed_prefix[0x10];
    unsigned long field_10;

    unsigned long GetField10();
};
#pragma pack(pop)

unsigned long ObjectWithField10::GetField10()
{
    return field_10;
}
