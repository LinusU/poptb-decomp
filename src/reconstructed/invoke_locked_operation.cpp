void *AcquireOperationLock(void);
long PerformLockedOperation(long first,long second,long third,void *lock);
void ReleaseOperationLock(void *lock);
long InvokeLockedOperation(long first,long second,long third)
{
 void *lock=AcquireOperationLock();
 long result;
 if(lock==0)
  return 0;
 result=PerformLockedOperation(first,second,third,lock);
 ReleaseOperationLock(lock);
 return result;
}
