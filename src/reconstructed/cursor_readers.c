unsigned long ReadCursorDword(unsigned char **cursor)
{
    unsigned char *next=*cursor+4;
    *cursor=next;
    return *(unsigned long *)(next-4);
}
unsigned __int64 ReadCursorQword(unsigned char **cursor)
{
    unsigned char *next=*cursor+8;
    *cursor=next;
    return *(unsigned __int64 *)(next-8);
}
unsigned short ReadCursorWord(unsigned char **cursor)
{
    unsigned char *next=*cursor+4;
    *cursor=next;
    return *(unsigned short *)(next-4);
}
unsigned long ReadCursorDwordDuplicate(unsigned char **cursor)
{
    unsigned char *next=*cursor+4;
    *cursor=next;
    return *(unsigned long *)(next-4);
}
unsigned __int64 ReadCursorQwordDuplicate(unsigned char **cursor)
{
    unsigned char *next=*cursor+8;
    *cursor=next;
    return *(unsigned __int64 *)(next-8);
}
