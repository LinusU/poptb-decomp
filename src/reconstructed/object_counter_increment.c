#pragma pack(push, 1)
struct ObjectWithCounter08 {
    unsigned char observed_prefix[0x08];
    unsigned long counter_08;

    unsigned long IncrementCounter08();
};
#pragma pack(pop)

unsigned long ObjectWithCounter08::IncrementCounter08()
{
    return ++counter_08;
}
