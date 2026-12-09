extern long OperationValue(void *);
unsigned long InvokeByteResult(void *value)
{
 return (unsigned char)OperationValue(value);
}
