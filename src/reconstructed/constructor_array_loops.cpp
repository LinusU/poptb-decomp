extern unsigned char image_data[];
extern void __fastcall ObjectCtorA(void *);
extern void __fastcall ObjectCtorB(void *);
extern void __fastcall ObjectCtorC(void *);
extern void __fastcall ObjectCtorD(void *);
extern void __fastcall ObjectCtorE(void *);

void ConstructArray283B0()
{
 int index;
 unsigned char *object=image_data+(0x67a348-0x402000);
 index=3;
 do {
   ObjectCtorA(object);
   object+=96;
   index--;
 } while (index>=0);
}

void ConstructArray7E2A0()
{
 int index;
 unsigned char *object=image_data+(0x985908-0x402000);
 index=11;
 do {
   ObjectCtorB(object);
   object+=8;
   index--;
 } while (index>=0);
}

void ConstructArray7E2D0()
{
 int index;
 unsigned char *object=image_data+(0x985980-0x402000);
 index=31;
 do {
   ObjectCtorB(object);
   object+=8;
   index--;
 } while (index>=0);
}

void ConstructArrayB6770()
{
 int index;
 unsigned char *object=image_data+(0x98f758-0x402000);
 index=11;
 do {
   ObjectCtorC(object);
   object+=24;
   index--;
 } while (index>=0);
}

void ConstructArrayB67E0()
{
 int index;
 unsigned char *object=image_data+(0x991620-0x402000);
 index=63;
 do {
   ObjectCtorA(object);
   object+=96;
   index--;
 } while (index>=0);
}

void ConstructArrayB6800()
{
 int index;
 unsigned char *object=image_data+(0x98f878-0x402000);
 index=63;
 do {
   ObjectCtorA(object);
   object+=96;
   index--;
 } while (index>=0);
}

void ConstructArrayE4590()
{
 int index;
 unsigned char *object=image_data+(0xa64c48-0x402000);
 index=5;
 do {
   ObjectCtorA(object);
   object+=96;
   index--;
 } while (index>=0);
}

void ConstructArrayE45B0()
{
 int index;
 unsigned char *object=image_data+(0xa33f20-0x402000);
 index=383;
 do {
   ObjectCtorD(object);
   object+=100;
   index--;
 } while (index>=0);
}

void ConstructArrayE4C30()
{
 unsigned char *object=image_data+(0xa3d520-0x402000);
 int index=255;
 do {
   ObjectCtorD(object);
   object+=100;
   index--;
 } while (index>=0);
}
