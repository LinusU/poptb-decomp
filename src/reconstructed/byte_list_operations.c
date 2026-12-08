int ByteTypeIsAvailable(unsigned long value)
{
    if(value!=0&&value!=6&&value!=0x13)return 1;
    return 0;
}
void ClearMatchingByte(unsigned char *bytes,unsigned long target)
{
    long index;
    for(index=0;index<3;index++){
        if(bytes[index]==target){
            bytes[index]=0;
            return;
        }
    }
}
