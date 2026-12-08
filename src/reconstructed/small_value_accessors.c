#pragma pack(push, 1)
typedef struct SmallValueObject {
    unsigned char observed_prefix[0x5c];
    unsigned long field_5c;
} SmallValueObject;

class WordValueObject {
public:
    unsigned long GetWord17e();
private:
    unsigned char observed_prefix[0x17e];
    unsigned short word_17e;
};
#pragma pack(pop)

unsigned long GetObjectField5c(SmallValueObject *object)
{
    return object->field_5c;
}

unsigned long WordValueObject::GetWord17e()
{
    return word_17e;
}

unsigned long __stdcall GetArgumentHighBits(unsigned long value)
{
    return value >> 0x1a;
}
