extern unsigned char image_data[];
struct S16 {
 int a,b,c,d;
 void M();
};
struct Obj {
 void M2(S16 *);
};
void Op127CD0(S16 *p)
{
 S16 local=*p;
 local.M();
 ((Obj*)&image_data[0xd05ae0-0x402000])->M2(&local);
}
