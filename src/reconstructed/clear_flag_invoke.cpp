extern unsigned char image_data[];
void Target8B480(void);
void ClearFlagAndInvoke(void *object)
{
 if (*(int *)((char *)object+0x28)) {
  image_data[0x895db0-0x402000]=1;
  return;
 }
 image_data[0x895db0-0x402000]=0;
 Target8B480();
}
