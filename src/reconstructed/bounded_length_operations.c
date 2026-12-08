long BoundedWordLengthInclusive(unsigned short *string,long limit)
{
    long remaining;
    unsigned short *cursor;
    cursor=string;
    remaining=limit;
    while(remaining!=0&&*cursor!=0){
        cursor++;
        remaining--;
    }
    if(remaining!=0&&*cursor==0)return (((long)cursor-(long)string)>>1)+1;
    return limit;
}

long BoundedByteLength(char *string,long limit)
{
    char *start=string;
    long remaining=limit;
    char *cursor=start;
    while(remaining--!=0&&*cursor!=0)cursor++;
    if(*cursor==0)return (long)cursor-(long)start;
    return limit;
}

long BoundedWordLength(unsigned short *string,long limit)
{
    long remaining;
    unsigned short *cursor;
    remaining=limit;
    cursor=string;
    while(remaining--!=0&&*cursor!=0)cursor++;
    if(*cursor==0)return ((long)cursor-(long)string)>>1;
    return limit;
}
