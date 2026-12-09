void FillStridedBytesAscending(void)
{
    long value=0;
    unsigned char *cursor=(unsigned char *)0x89ddea;

    do{
        *cursor=(unsigned char)value;
        cursor+=0xc65;
        value++;
    }while((unsigned long)cursor<0x8a0f7e);
}

void FillStridedWordsAscending(void)
{
    unsigned char *cursor;
    long value;

    value=0;
    cursor=(unsigned char *)0x8e0428;
    do{
        *(unsigned short *)(cursor+0x24)=(unsigned short)value;
        cursor+=0xb3;
        value++;
    }while(value<0x7d0);
}
