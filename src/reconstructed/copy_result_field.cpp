int Target998B0(void);
void CopyResultToField(void *object)
{
 if (Target998B0()) {
  *(int *)((char *)object+0x28)=1;
  return;
 }
 *(int *)((char *)object+0x28)=0;
}
