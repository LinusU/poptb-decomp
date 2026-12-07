/*
 * Byte-exact reconstruction of the type-five field predicate at PC RVA
 * 0x000de7b0. The +0xb2 byte selects between a signed byte at +0x2f and its
 * own high two bits; the adjacent setter at RVA 0x000de7f0 confirms the packed
 * relationship.
 *
 * The historical name and translation-unit boundary are not established.
 * See research/type-five-field-match.md.
 */
int TypeFiveFieldMatches(long object, long value)
{
    unsigned char *bytes = (unsigned char *)object;
    long field;

    if (bytes[0x2b] == 5) {
        if (bytes[0xb2] & 0x3f) {
            field = (signed char)bytes[0x2f];
            if (field == value)
                return 1;
        } else {
            field = bytes[0xb2] >> 6;
            if (field == value)
                return 1;
        }
    }
    return 0;
}
