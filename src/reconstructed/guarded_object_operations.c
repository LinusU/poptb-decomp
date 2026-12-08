void CopyFirstDwordAndSetFlags(unsigned char *object,unsigned long *source)
{
    *(unsigned long *)(object+0x57)=*source;
    *(unsigned long *)(object+0xc)|=0x1000;
    *(unsigned long *)(object+0xc)&=0xffffff7f;
}
long MaskedObjectField8(long guard,unsigned long *object,unsigned long mask)
{
    if(guard!=0&&object!=0)return object[2]&mask;
    return 0;
}
void GuardedByte2cWrite(long guard,unsigned char *object,unsigned char value)
{
    if(guard!=0&&object!=0){
        *(unsigned long *)(object+8)|=0x800;
        object[0x2c]=value;
    }
}
