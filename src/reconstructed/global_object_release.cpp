extern unsigned char image_data[];
extern void T15ad50x(int);
struct ObjF17 {
 void M();
};
void OpF17D0()
{
 ObjF17 *o=*(ObjF17 **)&image_data[0x5f0550-0x402000];
 if (o) {
  o->M();
  T15ad50x((int)o);
 }
 *(int *)&image_data[0x5f0550-0x402000]=0;
}
