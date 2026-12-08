void ExpandEvenBytesToWords(unsigned short input,unsigned short *output)
{
    union {
        unsigned short word;
        unsigned char bytes[2];
    } packed;

    packed.word=input;
    packed.bytes[0]&=0xfe;
    packed.bytes[1]&=0xfe;
    output[0]=(unsigned short)((packed.bytes[0]+1)<<8);
    output[1]=(unsigned short)((packed.bytes[1]+1)<<8);
}
