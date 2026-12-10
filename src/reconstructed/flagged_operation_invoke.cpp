extern unsigned char image_data[];
void Target5A3C0(int);
void TargetC3340(int);
void InvokeFlaggedOperation(void)
{
 if (!(image_data[0x895daa-0x402000]&0x40)) {
  Target5A3C0(2);
  return;
 }
 TargetC3340(0);
}
