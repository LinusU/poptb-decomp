/*
 * Byte-exact reconstruction of the byte range predicate at PC RVA 0x000f5050.
 * The historical name and translation-unit boundary are not established.
 * See research/byte-range.md.
 */
int ByteInRange(long object)
{
    int value = ((unsigned char *)object)[0];
    if (value >= 2 && value <= 0x11)
        return value;
    return 0;
}

unsigned long FindSpecialByte(unsigned char *bytes)
{
    long index;
    for (index = 0; index < 3; index++) {
        unsigned long value = *(index + bytes);
        if (value == 6 || value == 0x13)
            return *(index + bytes);
    }
    return 0;
}
