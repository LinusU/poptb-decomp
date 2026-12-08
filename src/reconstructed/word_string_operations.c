unsigned short *FindWordInString(unsigned short *string,unsigned short value)
{
    while(*string!=0&&*string!=value)string++;
    return *string==value?string:0;
}
