long PerformOperation(unsigned long first,unsigned long second,unsigned long third);
unsigned long InvokeOperationTest(unsigned long first,unsigned long second)
{
 unsigned long result=(unsigned long)PerformOperation(first,0,second);
 return result==0;
}
