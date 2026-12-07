/*
 * Byte-exact reconstruction of the ordered object flag update at PC RVA
 * 0x000f1500. Only the observed fields through +0x17 are modeled; this is not
 * a claim about the complete containing object layout.
 *
 * The historical name and translation-unit boundary are not established.
 * See research/object-flag-update.md.
 */
typedef struct ObjectFlagView {
    unsigned char prefix[0x0c];
    unsigned long flags_0c;
    unsigned char gap_10[4];
    unsigned long flags_14;
} ObjectFlagView;

void UpdateObjectFlags(ObjectFlagView *object, unsigned short *out)
{
    unsigned long flags = object->flags_14;
    flags |= 0x200000;
    object->flags_14 = flags;
    flags |= 0x4000;
    object->flags_14 = flags;
    object->flags_0c |= 0x2000000;
    *out = 0;
    object->flags_0c |= 0x100000;
}
