struct StateObject {
 void InvokeBaseReset();
 void ResetState();
};
void StateObject::ResetState()
{
 InvokeBaseReset();
 *(long *)((char *)this+0xc)=0;
 *(long *)((char *)this+0x10)=0;
 *(long *)((char *)this+0x14)=0;
}
