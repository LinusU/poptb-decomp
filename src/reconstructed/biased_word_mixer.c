void __fastcall MixBiasedWords(void *object,int unused,short *destination,short *source,long count)
{
    while(count!=0) {
        long value=(long)*source+(long)*destination;

        source++;
        value+=0x8000;
        if(value<0)value=0;
        else if(value>0xffff)value=0xffff;
        value-=0x8000;
        destination[0]=(short)value;
        destination++;
        count--;
    }
}
