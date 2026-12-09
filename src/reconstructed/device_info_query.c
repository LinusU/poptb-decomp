typedef unsigned char BYTE;
#include <string.h>
extern BYTE dta_58f150[];
#define FP5P(address) (*(long (__stdcall **)(long,long,long,long,long))(dta_58f150+((address)-0x58f150)))
struct DeviceInfo {
 BYTE output[16];
 long size;
 BYTE rest[96];
};
struct DeviceLinkNode {
 long next;
 long value;
};
class DeviceInfoObject {
public:
 long gap[22];
 long field58;
 long field5c;
 long field60;
 long GetDeviceInfo();
};
long DeviceInfoObject::GetDeviceInfo()
{
 DeviceInfo info;
 memset((char *)&info+16,0,100);
 info.size=100;
 FP5P(0xd0c8e0)((long)&info,0,0,gap[12],gap[13]);
 DeviceLinkNode **link=(DeviceLinkNode **)field60;
 if(link!=0) {
  DeviceLinkNode *node=*link;
  if(node!=0) {
   node->value=0;
   *(DeviceLinkNode **)field60=0;
   return 0;
  }
 } else {
  char *flag=(char *)field5c;
  if(flag!=0)*flag=1;
 }
 return 0;
}
