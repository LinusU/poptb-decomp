void PerformReleaseOperation(void *value);
void ReleaseIfBothPresent(void *guard,void *value)
{
 if(guard!=0&&value!=0)
  PerformReleaseOperation(value);
}
