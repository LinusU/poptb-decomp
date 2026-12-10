long PerformMaskedOperation(long first,long second);
long InvokeMaskedOperation(long first,long second)
{
 return PerformMaskedOperation(first,second&0xfff7ffff);
}
