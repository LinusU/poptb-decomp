void InitializeStridedWordArrays(unsigned char *object)
{
    unsigned long count;
    unsigned char *position=object+0x8a;
    count=0x11e;
    do {
        *(unsigned short *)position=0;
        position+=4;
        count--;
    } while(count);
    position=object+0x97e;
    count=0x1e;
    do {
        *(unsigned short *)position=0;
        position+=4;
        count--;
    } while(count);
    position=object+0xa72;
    count=0x13;
    do {
        *(unsigned short *)position=0;
        position+=4;
        count--;
    } while(count);
    *(unsigned short *)(object+0x48a)=1;
    *(unsigned long *)(object+0x169f)=0;
    *(unsigned long *)(object+0x169b)=0;
    *(unsigned long *)(object+0x16a7)=0;
    *(unsigned long *)(object+0x1693)=0;
}
