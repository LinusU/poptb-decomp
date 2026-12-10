extern unsigned char image_data[];
void PerformConditionalEntry8(void);
void InvokeConditionalEntry8(void)
{
 if((image_data[0x89c671-0x402000]&8)!=0)
  PerformConditionalEntry8();
}
void PerformConditionalEntry8(void)
{
}
