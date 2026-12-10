long *ErrorNumberAddress(void);
void MapErrorMode(long mode)
{
 switch(mode) {
 case 1:
  *ErrorNumberAddress()=0x21;
  break;
 case 2:
 case 3:
  *ErrorNumberAddress()=0x22;
  break;
 }
}
