void *memset(void *,int,unsigned int);
void *memcpy(void *,const void *,unsigned int);
#pragma intrinsic(memset,memcpy)

void ZeroBlock6513e0(void)
{
    memset((void *)0x6513e0,0,0x265b*4+2);
}

void ZeroBlocks683b70And96a1bf(void)
{
    memset((void *)0x683b70,0,0x19e*4+2);
    memset((void *)0x96a1bf,0,0xc0*4);
}

void ZeroBlock9556e0(void)
{
    memset((void *)0x9556e0,0,0x31*4);
}

void ZeroBlock969bd2(void)
{
    memset((void *)0x969bd2,0,0x6f*4);
}

void CopyBlock96a870To89b7a5(void)
{
    memcpy((void *)0x89b7a5,(void *)0x96a870,0x80*4);
}

void CopyBlock89b7a5To96a870(void)
{
    memcpy((void *)0x96a870,(void *)0x89b7a5,0x80*4);
}
