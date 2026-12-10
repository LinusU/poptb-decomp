typedef unsigned char BYTE;
extern BYTE dta_58f150[];
struct ModeObject{
 virtual void Method0();
 virtual void Method1();
 virtual void Method2();
 virtual void Method3();
 virtual void Method4(long first,long second,long third);
};
#define GlobalObject *(ModeObject **)(dta_58f150+(0x89ce71-0x58f150))
void InvokeGlobalMethodFive(void)
{
 if(GlobalObject!=0)
  (GlobalObject)->Method4(0,3,5);
}
