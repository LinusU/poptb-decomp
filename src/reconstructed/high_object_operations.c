struct ZeroedObject20 {
    unsigned long fields[5];
    ZeroedObject20();
};

ZeroedObject20::ZeroedObject20()
{
    fields[3]=0;
    fields[4]=0;
    fields[2]=0;
    fields[0]=0;
    fields[1]=0;
}

struct Object16E0D0 {
    unsigned char pad_00[0x2c];
    unsigned long field_2c;
    unsigned char pad_30[0x64];
    unsigned long field_94;

    void SetFlagAndField(unsigned long value);
};

void Object16E0D0::SetFlagAndField(unsigned long value)
{
    field_2c|=0x800;
    field_94=value;
}

struct Object12E060 {
    unsigned char pad_00[0xe0];
    unsigned long field_e0;
    unsigned char pad_e4[0x08];
    unsigned long field_ec;

    unsigned long GetConditionalField();
};

unsigned long Object12E060::GetConditionalField()
{
    if(field_e0!=0)return field_ec;
    return 0;
}

struct ZeroedObject12 {
    unsigned long fields[3];
    ZeroedObject12();
};

ZeroedObject12::ZeroedObject12()
{
    fields[0]=0;
    fields[2]=0;
    fields[1]=0;
}

struct NegatedObject8 {
    unsigned long fields[2];
    NegatedObject8();
};

NegatedObject8::NegatedObject8()
{
    fields[0]=0xffffffff;
    fields[1]=0;
}
