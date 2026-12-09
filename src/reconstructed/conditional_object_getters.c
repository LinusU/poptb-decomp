struct SelectObject {
    unsigned char gap[0x14];
    unsigned long field14;
    unsigned char gap2[0x14];
    unsigned long field2c;
};

struct ChildSelect {
    unsigned char gap[4];
    void *child;
    unsigned char gap2[0x10];
    unsigned long field18;
};

struct CountObject {
    unsigned char gap[8];
    unsigned long *table;
};

long __fastcall SelectObjectField(SelectObject *object)
{
    return object->field14!=0?object->field14:object->field2c;
}

long __fastcall GetSelectedField18(ChildSelect *object)
{
    if(object->child==0)return -1;
    return object->field18;
}

long __fastcall GetTableCountChecked(CountObject *object)
{
    if(object->table==0)return -1;
    return *object->table;
}
