long PerformBufferOperation(long first,long second,long size);
long InvokeBufferOperation64(long first,long second)
{
 return PerformBufferOperation(first,second,0x40);
}
