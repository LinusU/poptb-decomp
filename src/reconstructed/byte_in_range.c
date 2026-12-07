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
