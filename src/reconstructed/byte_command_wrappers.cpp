void PerformByteCommand(long mode,const void *command,long size,long first,long second);
void InvokeByteCommand22(unsigned char value)
{
 unsigned char command[4];
 command[3]=value;
 command[2]=0x16;
 PerformByteCommand(-2,command+2,2,0,0);
}
void InvokeByteCommand23(unsigned char value)
{
 unsigned char command[4];
 command[3]=value;
 command[2]=0x17;
 PerformByteCommand(-2,command+2,2,0,0);
}
