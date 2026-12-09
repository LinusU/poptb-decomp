struct IndexedWordPairCodegenObject {
    unsigned char gap[0x10];
    unsigned long field;
};
static unsigned long __fastcall IndexedWordPairCodegenGetter(struct IndexedWordPairCodegenObject *object)
{
    return object->field;
}
static void IndexedWordPairCodegenPredecessor(unsigned char *base,unsigned long *output,long index)
{
    unsigned char *entry=base+index*8;
    output[0]=*(unsigned short *)(entry-0xfc);
    output[1]=*(unsigned short *)(entry-0xfa);
}

void CopyIndexedWordPairDuplicate(unsigned char *base,unsigned long *output,long index)
{
    unsigned char *entry=base+index*8;
    output[0]=*(unsigned short *)(entry-0xfc);
    output[1]=*(unsigned short *)(entry-0xfa);
}
