extern unsigned char image_data[];
void GuardedTailTarget();
int CdeclBoolTarget(void *object, int value);

void GuardedFieldTail(void *arg)
{
 if (!(image_data[0x89c661-0x402000] & 2)) {
   if (*(int *)((char *)arg+0x1b)==1)
     GuardedTailTarget();
 }
}

int SignExtendedBoolCall(void *object)
{
 int value=(signed char)image_data[0x89c6f0-0x402000];
 return CdeclBoolTarget(object,value)!=0;
}
