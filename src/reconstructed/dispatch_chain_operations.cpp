extern unsigned char image_data[];
extern void T29070();
extern void T7e660();
extern void T2ced0();
extern void T29160();
extern void T29170();

void Chain1fb8()
{
    T29070();
    if (!(image_data[0x5fc9f5 - 0x402000] & 1))
        T7e660();
    if (image_data[0x5fc9f5 - 0x402000] & 1)
        T2ced0();
    T29160();
    T29170();
}
