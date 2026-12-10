struct FlaggedObject {
 unsigned char data[0x10];
 unsigned long flags;
 void InvokeOperation(long value,long mode);
 void InvokeFlaggedOperation(long value);
};
void FlaggedObject::InvokeFlaggedOperation(long value)
{
 flags|=1;
 InvokeOperation(value,1);
}
