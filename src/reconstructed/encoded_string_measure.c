typedef unsigned short WORD;

long MeasureEncodedString(WORD *string)
{
    long result=0;

    while(*string!=0) {
        if(*string==0x31)result+=2;
        else result+=6;
        string++;
    }
    return result;
}
