extern unsigned char image_data[];
extern int TB2670();
struct Obj89e {
 void M();
};
void Op89e10()
{
 if (TB2670()) {
  if (*(int *)&image_data[0x5ae2f4-0x402000]==0) {
   *(int *)&image_data[0x5ae2f4-0x402000]=1;
   if (*(int *)&image_data[0x89ce75-0x402000])
    ((Obj89e *)*(int *)&image_data[0x89ce75-0x402000])->M();
  }
 } else {
  *(int *)&image_data[0x5ae2f4-0x402000]=0;
 }
}
