extern long OperationAtIndex(long);
long InvokePreviousIndex(long index)
{
 return OperationAtIndex(index-1);
}
