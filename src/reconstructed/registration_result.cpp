long PerformRegistration(long value);
long InvokeRegistration(long value)
{
 long result=PerformRegistration(value);
 return result==0?-1:0;
}
