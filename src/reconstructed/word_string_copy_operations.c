unsigned short *AppendWordString(unsigned short *dest,unsigned short *src)
{
    unsigned short *start=dest;
    unsigned short *cursor=start;
    unsigned short value;
    unsigned short *out;

    while(*cursor!=0)cursor++;
    do{
        value=*src;
        out=cursor++;
        *out=value;
        src++;
    }while(value!=0);
    return start;
}

unsigned short *CopyWordString(unsigned short *dest,unsigned short *src)
{
    unsigned short *start=dest;
    unsigned short *cursor=start;
    unsigned short value;
    unsigned short *out;

    do{
        value=*src;
        out=cursor++;
        *out=value;
        src++;
    }while(value!=0);
    return start;
}
