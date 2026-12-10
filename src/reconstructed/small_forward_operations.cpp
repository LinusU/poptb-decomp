extern unsigned char image_data[];
extern int QueryC4E00();
void FwdTarget(int first, int second);
void ResetTarget(void *object, int mode);

void InitOrClear30(void *object)
{
 int result=QueryC4E00();
 if (result)
   *(int *)((char *)object+0x30)=1;
 else
   *(int *)((char *)object+0x30)=0;
}

void ForwardWordPair(void *object)
{
 FwdTarget(0,(int)*(short *)((char *)object+2));
}

void ResetWhenActive(void *object)
{
 if (*(int *)&image_data[0x5d4698-0x402000]!=0) {
   *(int *)((char *)object+0x1c)=0;
   *(int *)((char *)object+0x20)=0;
   *(int *)&image_data[0x5d4698-0x402000]=0;
 }
 ResetTarget(object,0);
}
