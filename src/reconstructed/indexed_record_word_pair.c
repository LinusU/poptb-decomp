void CopyIndexedRecordWords(unsigned long *object,unsigned long *output,long index)
{
    index-=32;
    output[0]=*(unsigned short *)(((unsigned long *)object[1])[index]+4);
    output[1]=*(unsigned short *)(((unsigned long *)object[1])[index]+6);
}
