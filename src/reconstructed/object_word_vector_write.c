#pragma pack(push, 1)
struct ObjectWithWordVector {
    unsigned short word_00;
    unsigned short word_02;
    unsigned short word_04;
    unsigned short word_06;

    void WriteWordVector(unsigned short first, unsigned short second, unsigned short third, unsigned short fourth);
};
#pragma pack(pop)

void ObjectWithWordVector::WriteWordVector(unsigned short first, unsigned short second, unsigned short third, unsigned short fourth)
{
    word_00 = first;
    word_02 = second;
    word_04 = third;
    word_06 = fourth;
}
