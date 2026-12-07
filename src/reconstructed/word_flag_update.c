/*
 * Byte-exact reconstruction of the packed-word flag update at PC RVA
 * 0x0000cbd0. Only the observed prefix through the word at +0x35 is modeled;
 * this is not a claim about the complete containing object layout.
 *
 * The historical name and translation-unit boundary are not established.
 * See research/word-flag-update.md.
 */
#pragma pack(push, 1)
typedef struct WordFlagObject {
    unsigned char prefix[0x35];
    unsigned short flags;
} WordFlagObject;
#pragma pack(pop)

void SetClearWordFlags(WordFlagObject *object)
{
    unsigned short flags = object->flags;
    flags |= 0x400;
    object->flags = flags;
    flags &= 0xf7ff;
    object->flags = flags;
}
