struct Record10bc90 {
    unsigned char padding[0x68];
    unsigned char byte68;
    unsigned short word6a;
    unsigned short word6c;
    unsigned short word6e;
    unsigned short word70;
    unsigned short word72;
};

void WriteRecordFields(struct Record10bc90 *object,char first,long second,long third,long fourth,long fifth)
{
    object->byte68=first;
    object->word6a=second;
    object->word6e=third;
    object->word70=fourth;
    object->word72=fifth;
    object->word6c=third;
}
