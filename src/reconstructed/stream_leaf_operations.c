struct StreamObject {
    unsigned char gap[0x38];
    unsigned long position;
    unsigned long end;
    long Consume(unsigned long unused,unsigned long amount,unsigned long *consumed);
};

long StreamObject::Consume(unsigned long unused,unsigned long amount,unsigned long *consumed)
{
    unsigned long count=end-position;

    (void)unused;
    count=count<amount?count:amount;
    *consumed=count;
    position+=count;
    return position>=end;
}

long __stdcall MaskLowBit(long value)
{
    return value&1;
}
