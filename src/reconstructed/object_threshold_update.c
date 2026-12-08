void UpdateObjectThreshold(unsigned char *object)
{
    unsigned long flags=*(unsigned long *)(object+0x10);
    if(!(flags&0x100000)) {
        short value=*(short *)(object+0x84);
        short divisor=100;
        long limit=value/divisor;
        long counter;
        unsigned char bytecounter;
        object[0x32]=0x40;
        if(limit<=0)limit=1;
        bytecounter=object[0x31];
        bytecounter++;
        counter=bytecounter;
        object[0x31]=bytecounter;
        if(counter>=limit) {
            flags|=0x100000;
            *(unsigned long *)(object+0x10)=flags;
        }
    }
}
