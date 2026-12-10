long PerformStaticDataOperation(long first,long second,const void *data);
long InvokeStaticDataOperation(long first,long second)
{
 return PerformStaticDataOperation(first,second,(const void *)0x5e3c60);
}
