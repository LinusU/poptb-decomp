extern unsigned char image_data[];
extern void T116890a(int a, int b, int c);
extern void T116890b(int a, int b, int c);
void Dispatch116890(int p1, int p2, int p3)
{
 if (image_data[0x5da074-0x402000]&4)
   T116890a(p1,p2,p3);
 else
   T116890b(p1,p2,p3);
}
