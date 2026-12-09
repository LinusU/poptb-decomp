void CopyIndexedWordPair(unsigned char *base,unsigned long *output,long index)
{
    unsigned char *entry=base+index*8;
    output[0]=*(unsigned short *)(entry-0xfc);
    output[1]=*(unsigned short *)(entry-0xfa);
}
