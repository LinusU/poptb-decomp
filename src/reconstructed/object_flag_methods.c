#pragma pack(push, 1)
struct ObjectWithFlagMethods {
    unsigned char observed_prefix[0x04];
    unsigned long field_04;
    unsigned long flags_08;

    unsigned long GetField04();
    void SetFlagBits(unsigned long mask);
    void ClearFlagBits(unsigned long mask);
    long NegativeResultTwoArguments(unsigned long first, unsigned long second);
    long NegativeResultOneArgument(unsigned long value);
    long NegativeResultTwoArgumentsAgain(unsigned long first, unsigned long second);
    long ZeroResult();
};
#pragma pack(pop)

unsigned long ObjectWithFlagMethods::GetField04()
{
    return field_04;
}

void ObjectWithFlagMethods::SetFlagBits(unsigned long mask)
{
    flags_08 |= mask;
}

void ObjectWithFlagMethods::ClearFlagBits(unsigned long mask)
{
    flags_08 &= ~mask;
}

long ObjectWithFlagMethods::NegativeResultTwoArguments(unsigned long first, unsigned long second)
{
    return -1;
}

long ObjectWithFlagMethods::NegativeResultOneArgument(unsigned long value)
{
    return -1;
}

long ObjectWithFlagMethods::NegativeResultTwoArgumentsAgain(unsigned long first, unsigned long second)
{
    return -1;
}

long ObjectWithFlagMethods::ZeroResult()
{
    return 0;
}
