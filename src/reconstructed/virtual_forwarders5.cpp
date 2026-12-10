extern unsigned char image_data[];

struct ForwarderBase5 {
 virtual void slot0();
 virtual void slot1();
 virtual void slot2();
 virtual void slot3();
 virtual void slot4();
 virtual void slot5(int, int, int, int, int);
 virtual void slot6(int, int, int, int, int);
};

struct Forwarder5A : ForwarderBase5 {
 void Forward(int a, int b, int c, int d, int e);
};

struct Forwarder5B : ForwarderBase5 {
 void Forward(int a, int b, int c, int d, int e);
};

struct Forwarder5C : ForwarderBase5 {
 void Forward(int a, int b, int c, int d, int e);
};

struct Forwarder5D : ForwarderBase5 {
 void Forward(int a, int b, int c, int d, int e);
};

void Forwarder5A::Forward(int a, int b, int c, int d, int e)
{
 if (image_data[0xd05b14-0x402000]&4)
  slot5(a,b,c,d,e);
 else
  slot6(a,b,c,d,e);
}

void Forwarder5B::Forward(int a, int b, int c, int d, int e)
{
 if (image_data[0xd05b14-0x402000]&4)
  slot5(a,b,c,d,e);
 else
  slot6(a,b,c,d,e);
}

void Forwarder5C::Forward(int a, int b, int c, int d, int e)
{
 if (image_data[0xd05b14-0x402000]&4)
  slot5(a,b,c,d,e);
 else
  slot6(a,b,c,d,e);
}

void Forwarder5D::Forward(int a, int b, int c, int d, int e)
{
 if (image_data[0xd05b14-0x402000]&4)
  slot5(a,b,c,d,e);
 else
  slot6(a,b,c,d,e);
}
