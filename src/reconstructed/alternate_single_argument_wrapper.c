extern void ProcessSingleArgument(void *value);
void ForwardSingleArgumentDuplicate(void *value)
{
 ProcessSingleArgument(value);
}
