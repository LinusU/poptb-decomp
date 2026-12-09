extern long ValidateObjectArgument(void *value);
long ValidateObjectIfPresent(void *value)
{
 if(value==0)return 0;
 return ValidateObjectArgument(value);
}
