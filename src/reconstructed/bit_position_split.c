void SplitBitPosition(long value,long *remainder,long *quotient)
{
    long high=value/8;
    *quotient=high;
    *remainder=value-high*8;
}
