extern unsigned char image_data[];
void Target8B500(void);
void Target8B8D0(void);
void SetFlagAndInvoke(void *object)
{
 if (*(int *)((char *)object+0x28)) {
  image_data[0x895db1-0x402000]=1;
  Target8B500();
  return;
 }
 image_data[0x895db1-0x402000]=0;
 Target8B8D0();
}
