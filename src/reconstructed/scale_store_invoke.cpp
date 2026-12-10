extern unsigned char image_data[];
void TargetA3530(void);
void ScaleStoreAndInvoke(void *object)
{
 int value=*(int *)((char *)object+0x34)/150+0x4c;
 if (value<0)
  value=0;
 if (value>0x200)
  value=0x200;
 *(short *)&image_data[0x89d16f-0x402000]=value;
 TargetA3530();
}
