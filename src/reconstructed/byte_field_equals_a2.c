/*
 * Byte-exact reconstruction of the +0xa2 byte-field equality predicate at PC
 * RVA 0x000f24a0. The adjacent getter and setter use the same unsigned-byte
 * field, supporting this narrow load before promotion for the comparison.
 *
 * The historical name and translation-unit boundary are not established.
 * See research/byte-field-equals-a2.md.
 */
int ByteFieldEqualsA2(long object, long value)
{
    return ((unsigned char *)object)[0xa2] == value;
}
