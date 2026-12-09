extern void ReleaseSingleArgument(void *value);
void ReleaseIfNonNull(void *value)
{
 if(value!=0) {
  ReleaseSingleArgument(value);
 }
}
