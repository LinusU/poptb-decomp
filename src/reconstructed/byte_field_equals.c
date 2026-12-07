/*
 * Byte-exact reconstruction of the byte-field equality predicate at PC RVA
 * 0x000f2460. The adjacent getter and setter use the same unsigned-byte field
 * at +0xaf, supporting this narrow load before promotion for the comparison.
 *
 * The historical name and translation-unit boundary are not established.
 * See research/byte-field-equals.md.
 */
int ByteFieldEquals(long object, long value)
{
    return ((unsigned char *)object)[0xaf] == value;
}
