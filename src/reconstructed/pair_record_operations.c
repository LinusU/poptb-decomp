void StoreFourFields(unsigned long *output,unsigned long first,unsigned long second,unsigned long third,unsigned long fourth)
{
    output[0]=first;
    output[1]=second;
    output[2]=third;
    output[3]=fourth;
}
void StoreZeroedPairCopy(unsigned long *output,unsigned long *input)
{
    output[1]=0;
    output[0]=0;
    output[2]=input[0];
    output[3]=input[1];
}
