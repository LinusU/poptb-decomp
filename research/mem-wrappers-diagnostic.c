extern void *malloc_55c210(long);
extern void free_55bdd0(void *);

void *MemAlloc(long size)
{
    if (size == 0)
        return 0;
    return malloc_55c210(size);
}

void MemFree(void *p)
{
    free_55bdd0(p);
}
