void *memset(void*,int,unsigned int);
#pragma intrinsic(memset)
void ClearThreeFields(void *object){memset(object,0,12);}
