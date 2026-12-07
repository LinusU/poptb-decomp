/*
 * Byte-exact reconstruction of the nested byte-field predicate at PC RVA
 * 0x000baaf0. It returns true when the byte at +0x9e is 4 and the byte at
 * +0x2f differs from its second argument.
 *
 * The historical name and translation-unit boundary are not established.
 * See research/detached-byte-predicate.md.
 */
unsigned char DetachedWithDifferentByte(long object, unsigned char value)
{
    unsigned char result = 0;
    unsigned char *bytes = (unsigned char *)object;

    if (bytes[0x9e] == 4) {
        if (bytes[0x2f] != value)
            result = 1;
    }
    return result;
}
