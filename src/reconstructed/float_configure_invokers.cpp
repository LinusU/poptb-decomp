extern unsigned char image_data[];

struct FloatConfigureObject {
 void Configure(int selector, float x, float y, float z);
};

void InvokeConfigure895A0()
{
 ((FloatConfigureObject *)(image_data+(0x98cea8-0x402000)))->Configure(13,1.0f,5.0f,2.0f);
}

void InvokeConfigure109B90()
{
 ((FloatConfigureObject *)(image_data+(0xa69148-0x402000)))->Configure(15,1.0f,3.0f,0.5f);
}

void InvokeConfigure109BB0()
{
 ((FloatConfigureObject *)(image_data+(0xa69138-0x402000)))->Configure(17,1.0f,5.0f,1.0f);
}

void InvokeConfigure109BD0()
{
 ((FloatConfigureObject *)(image_data+(0xa69120-0x402000)))->Configure(22,1.0f,3.0f,1.0f);
}

void InvokeConfigure109BF0()
{
 ((FloatConfigureObject *)(image_data+(0xa69110-0x402000)))->Configure(11,1.0f,4.0f,0.5f);
}
