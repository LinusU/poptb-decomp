extern unsigned char image_data[];
void Target59940(int);
void Target5A3C0(int);
void StoreAndInvokePair(void)
{
 *(unsigned int *)&image_data[0x59d104-0x402000]=1;
 Target59940(0);
 Target5A3C0(0);
}
