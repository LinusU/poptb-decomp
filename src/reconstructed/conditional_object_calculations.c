struct ObjectOrFields {
    unsigned char gap[0xc];
    unsigned long flags;
    unsigned char gap2[0x24];
    unsigned long field34;
    unsigned char gap3[0x1c];
    unsigned long field54;
    unsigned char gap4[0x1c];
    unsigned long field74;
};
struct ObjectAlignedWord {
    unsigned char gap[0x40];
    unsigned long magic;
    unsigned char gap2[8];
    unsigned short count;
};

unsigned long __fastcall SetFlagWhenObjectFieldsNonzero(struct ObjectOrFields *object)
{
    if((object->field74|object->field54|object->field34)!=0)object->flags|=8;
    return 0x80;
}

unsigned long __fastcall GetAlignedObjectWord(struct ObjectAlignedWord *object)
{
    unsigned long result=((unsigned long)object->count+7)&~7UL;
    if(object->magic==0x4d424c49)result+=result;
    return result;
}
