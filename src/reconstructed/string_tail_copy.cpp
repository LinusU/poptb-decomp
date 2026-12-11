#include <string.h>
#pragma intrinsic(strlen)
extern void TM(void*,void*,unsigned);
void Op161D50(char *p1,int p2)
{
 if (p2)
  TM(p1+p2,p1,strlen(p1)+1);
}
