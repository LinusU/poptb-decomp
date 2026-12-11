extern unsigned char image_data[];
extern void T12A7A0x(int);
extern void T9B620x();
extern void T29FF0x();
extern void T80510x();
extern void T0A4450x();
extern void T9B630x();
int Op7FE90(int p1,int p2)
{
 T12A7A0x(0x7d);
 T9B620x();
 T29FF0x();
 *(int *)&image_data[0x89c699-0x402000]=p2;
 *(short *)&image_data[0x89c6bf-0x402000]=(short)p1;
 T80510x();
 T0A4450x();
 T9B630x();
 return 0;
}
