extern unsigned long object_active;
extern unsigned long object_value;
unsigned long GetGuardedGlobalValue(void)
{
 if(object_active==0)return 0;
 return object_value;
}
