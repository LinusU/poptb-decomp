void ProcessMode(unsigned char mode);
void InvokeProcessMode(unsigned char value)
{
 ProcessMode(value>=1);
}
