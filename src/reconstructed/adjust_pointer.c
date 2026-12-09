long AddScaledIndex(long base,long index)
{
    return base+index*3;
}

unsigned long AdjustPointer(unsigned long base,long *adjustment)
{
    unsigned long result=base+adjustment[0];
    long offset=adjustment[1];
    if(offset>=0) {
        result+=*(unsigned long *)(*(unsigned long *)(base+offset)+adjustment[2]);
        result+=offset;
    }
    return result;
}
