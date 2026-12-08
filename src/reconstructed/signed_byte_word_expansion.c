const signed char *ExpandSignedBytesToWords(short *destination,const signed char *source)
{
    short value;
    short *current;
    const signed char *input=source;
    short *output=destination;
    do {
        current=output++;
        value=*input++;
        *current=value;
    } while(value!=0);
    return input;
}
