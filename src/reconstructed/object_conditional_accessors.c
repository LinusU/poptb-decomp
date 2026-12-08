#pragma pack(push, 1)
class ConditionalAccessObject {
public:
    unsigned long Method12d450();
    unsigned long Method174dc0();
    long Method175420();
private:
    unsigned char observed_prefix[0x08];
    ConditionalAccessObject *field_08;
    ConditionalAccessObject *field_0c;
    unsigned char observed_gap[0x0c];
    unsigned long field_1c;
};
#pragma pack(pop)
unsigned long ConditionalAccessObject::Method12d450()
{
    return field_1c >= 1;
}
unsigned long ConditionalAccessObject::Method174dc0()
{
    if (field_0c == 0) {
        return 0;
    }
    return field_0c->field_1c;
}
long ConditionalAccessObject::Method175420()
{
    if (field_08 != 0) {
        return (long)*(unsigned long *)field_08;
    }
    return -1;
}
