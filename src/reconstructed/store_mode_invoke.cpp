extern unsigned char image_data[];
struct ModeObject {
 unsigned char gap[0x24];
 unsigned char mode;
};
void InvokeModeOperation(int mode);
void StoreModeAndInvoke(ModeObject *object,int invoke)
{
 image_data[0x89569b-0x402000]=object->mode;
 if(invoke)
  InvokeModeOperation(0);
}
