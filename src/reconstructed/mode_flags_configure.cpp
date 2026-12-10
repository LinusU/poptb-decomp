extern unsigned char image_data[];

void TargetModeOperationA(int);
void TargetModeOperationB(int, int);

void ConfigureModeFlags(char enabled)
{
 unsigned long *flags=(unsigned long *)&image_data[0x89c661-0x402000];
 *flags&=0xfdffffff;
 *flags&=0xfbffffff;
 if (enabled) {
  *flags|=0x2000000;
  TargetModeOperationA(1);
  return;
 }
 *flags|=0x4000000;
 if (*flags&8)
  TargetModeOperationB(1,0);
 TargetModeOperationA(1);
}
