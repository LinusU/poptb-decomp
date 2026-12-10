typedef unsigned char BYTE;
extern BYTE dta_58f150[];
struct GlobalController{
 void Operation(long first,long second,long third);
};
#define GlobalControllerInstance *(GlobalController **)(dta_58f150+(0xafc2f4-0x58f150))
void InvokeGlobalOperation(long first,long second,long third)
{
 GlobalController *controller=GlobalControllerInstance;
 if(controller!=0)
  controller->Operation(first,second,third);
}
