extern unsigned char image_data[];
void PerformConditionalEntry2(void);
void InvokeConditionalEntry2(void)
{
 if((image_data[0x49a668]&2)!=0)
  PerformConditionalEntry2();
}
void PerformConditionalEntry2(void)
{
}
