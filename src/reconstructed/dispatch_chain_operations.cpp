extern unsigned int image_data[];

extern void T1fb80a();
extern void T1fb80b();
extern void T1fb80c();
extern void T1fb80d();
extern void T1fb80e();
void Chain1fb8()
{
 T1fb80a();
 if (((unsigned char *)image_data)[(0x5fc9f5-0x402000)/1]) {
   T1fb80b();
   if (!((unsigned char *)image_data)[(0x5fc9f5-0x402000)/1])
     T1fb80c();
   T1fb80d();
   T1fb80e();
 }
}
