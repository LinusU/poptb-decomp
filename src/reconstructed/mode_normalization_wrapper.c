typedef unsigned char BYTE;

extern void ProcessMode(BYTE mode);

void NormalizeMode(BYTE mode)
{
    if(mode==0)mode=2;
    ProcessMode(mode);
}
