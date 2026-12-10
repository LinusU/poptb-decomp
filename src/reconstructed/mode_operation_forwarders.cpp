long InvokeModeOperationImplementation(long value,long mode,long flags);
long InvokeModeOperation0(long value)
{
 return InvokeModeOperationImplementation(value,0,0);
}
long InvokeModeOperation1(long value)
{
 return InvokeModeOperationImplementation(value,1,0);
}
