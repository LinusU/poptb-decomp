/*
 * Byte-exact reconstruction of the object byte setter at PC RVA 0x000f2220.
 * Only the observed fields through +0x5bc are modeled; this is not a claim
 * about the complete containing object layout.
 *
 * The historical name and translation-unit boundary are not established.
 * See research/object-byte-setter.md.
 */
typedef struct ObjectBytes {
    unsigned char prefix_5ae[0x5ae];
    unsigned short word_5ae;
    unsigned char gap_5b0[0x0b];
    unsigned char byte_5bb;
    unsigned char byte_5bc;
} ObjectBytes;

union BytePair {
    struct {
        unsigned char lo;
        unsigned char hi;
    } bytes;
    unsigned short word;
};

void SetObjectBytes(ObjectBytes *object, unsigned char a, unsigned char b,
                    long c, long d)
{
    union BytePair pair;

    object->byte_5bb = a;
    object->byte_5bc = b;
    pair.bytes.lo = (unsigned char)c;
    pair.bytes.hi = (unsigned char)d;
    object->word_5ae = pair.word;
}
