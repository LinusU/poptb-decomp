/*
 * Byte-exact reconstruction of the ordered object flag clear at PC RVA
 * 0x000f1590. Only the observed fields through +0x1d are modeled; this is not
 * a claim about the complete containing object layout.
 *
 * The historical name and translation-unit boundary are not established.
 * See research/object-flag-clear.md.
 */
typedef struct ObjectFlagView {
    unsigned char prefix[0x0c];
    unsigned long flags_0c;
    unsigned char gap_10[4];
    unsigned long flags_14;
    unsigned char gap_18[4];
    unsigned short word_1c;
} ObjectFlagView;

void ClearObjectFlags(ObjectFlagView *object, unsigned short *out)
{
    unsigned long flags_14 = object->flags_14;
    unsigned long flags_0c = object->flags_0c;
    flags_0c &= 0xffefffff;
    flags_14 &= 0xffffbfff;
    object->flags_0c = flags_0c;
    object->flags_14 = flags_14;
    flags_14 &= 0xffdfffff;
    flags_0c &= 0xfdffffff;
    object->flags_14 = flags_14;
    object->flags_0c = flags_0c;
    *out = 0;
    object->word_1c = 0;
}
