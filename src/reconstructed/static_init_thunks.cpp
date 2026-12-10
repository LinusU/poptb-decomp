extern unsigned char image_data[];
extern void __fastcall ConstructSharedObject(void *);
extern void RegisterExitOperation(void *);

void StaticInitializeA()
{
 ConstructSharedObject(image_data+(0x749e50-0x402000));
 RegisterExitOperation(image_data+(0x45d830-0x402000));
}

void StaticInitializeB()
{
 ConstructSharedObject(image_data+(0x749e88-0x402000));
 RegisterExitOperation(image_data+(0x45d860-0x402000));
}
