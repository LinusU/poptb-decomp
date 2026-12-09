extern void *AllocateObjectBlock(void);

void *AllocateObjectPlusEight(void)
{
    return (char *)AllocateObjectBlock()+8;
}

void *AllocateObjectPlusTwelve(void)
{
    return (char *)AllocateObjectBlock()+12;
}
