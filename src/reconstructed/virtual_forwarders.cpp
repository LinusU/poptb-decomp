extern unsigned char image_data[];

struct ForwarderBase {
 virtual void slot0();
 virtual void slot1();
 virtual void slot2(int, int, int);
 virtual void slot3(int, int, int);
};

struct Forwarder0 : ForwarderBase {
 void Forward(int a, int b, int c);
};

struct Forwarder1 : ForwarderBase {
 void Forward(int a, int b, int c);
};

struct Forwarder2 : ForwarderBase {
 void Forward(int a, int b, int c);
};

struct Forwarder3 : ForwarderBase {
 void Forward(int a, int b, int c);
};

void Forwarder0::Forward(int a, int b, int c)
{
 if (image_data[0xd05b14-0x402000]&4)
  slot2(a,b,c);
 else
  slot3(a,b,c);
}

void Forwarder1::Forward(int a, int b, int c)
{
 if (image_data[0xd05b14-0x402000]&4)
  slot2(a,b,c);
 else
  slot3(a,b,c);
}

void Forwarder2::Forward(int a, int b, int c)
{
 if (image_data[0xd05b14-0x402000]&4)
  slot2(a,b,c);
 else
  slot3(a,b,c);
}

void Forwarder3::Forward(int a, int b, int c)
{
 if (image_data[0xd05b14-0x402000]&4)
  slot2(a,b,c);
 else
  slot3(a,b,c);
}
