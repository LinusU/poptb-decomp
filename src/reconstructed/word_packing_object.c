struct WordPackingObject {
    unsigned long field00;
    unsigned long field04;
    unsigned long field08;
    unsigned short field0c;
    unsigned short padding0e;
    unsigned long field10;
    unsigned long field14;
    unsigned long field18;
    unsigned long field1c;

    unsigned long DuplicateWord(unsigned short value);
    WordPackingObject *ResetFields();
};

unsigned long WordPackingObject::DuplicateWord(unsigned short value)
{
    union {
        unsigned short words[2];
        unsigned long dword;
    } packed;

    packed.words[0]=value;
    packed.words[1]=value;
    return packed.dword;
}

WordPackingObject *WordPackingObject::ResetFields()
{
    field0c=0;
    field10=0;
    field1c=0;
    field08=0;
    field18=0;
    return this;
}
