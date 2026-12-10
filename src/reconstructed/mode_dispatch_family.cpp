extern unsigned char image_data[];
void TailAltImpl();
void FallbackImpl(int selector);

void DispatchEntry4()
{
 if (*(int *)&image_data[0xa6905c-0x402000]) {
   TailAltImpl();
   return;
 }
 FallbackImpl(0x4);
}

void DispatchEntry5()
{
 if (*(int *)&image_data[0xa6905c-0x402000]) {
   TailAltImpl();
   return;
 }
 FallbackImpl(0x5);
}

void DispatchEntry9()
{
 if (*(int *)&image_data[0xa6905c-0x402000]) {
   TailAltImpl();
   return;
 }
 FallbackImpl(0x9);
}

void DispatchEntryB()
{
 if (*(int *)&image_data[0xa6905c-0x402000]) {
   TailAltImpl();
   return;
 }
 FallbackImpl(0xb);
}

void DispatchEntryGlobal()
{
 if (*(int *)&image_data[0xa6905c-0x402000]) {
   TailAltImpl();
   return;
 }
 FallbackImpl(*(int *)&image_data[0x5d4688-0x402000]);
}
