/*
 * Byte-exact reconstruction of the range checksum at PC RVA 0x0009afb0.
 *
 * The reference sums little-endian dwords while start < end, then corrects an
 * over-run by backing up four bytes and summing the remaining bytes. This
 * preserves the original overlap/over-read behavior; it is not a conventional
 * bounds-safe checksum. The historical name and translation-unit boundary are
 * not established. See research/range-checksum.md.
 */
long ChecksumRange(const unsigned char *start, const unsigned char *end)
{
    long sum = 0;
    const unsigned char *limit = end;
    const unsigned char *p = start;

    while ((unsigned long)p < (unsigned long)limit) {
        sum += *(const long *)p;
        p += 4;
    }
    if ((unsigned long)p > (unsigned long)limit) {
        p -= 4;
        while ((unsigned long)p < (unsigned long)limit) {
            sum += *p++;
        }
    }
    return sum;
}
