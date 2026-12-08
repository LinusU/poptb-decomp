struct ZeroedObject16 {
    unsigned long field_00;
    unsigned long field_04;
    unsigned long field_08;
    unsigned long field_0c;

    ZeroedObject16();
};

ZeroedObject16::ZeroedObject16()
{
    field_0c = 0;
    field_08 = 0;
    field_04 = 0;
    field_00 = 0;
}
