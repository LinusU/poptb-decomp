int WideStringLength(const unsigned short *text)
{
    const unsigned short *cursor;

    cursor = text;
    while (*cursor++)
        ;
    return cursor - text - 1;
}
