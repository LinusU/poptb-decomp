/*
 * Byte-exact reconstruction of the signed-word nonnegative clamp at PC RVA
 * 0x000e96d0. Only the observed prefix through the word at +0x2 is modeled;
 * this is not a claim about the complete containing object layout.
 *
 * The historical name and translation-unit boundary are not established.
 * See research/word-clamp.md.
 */
typedef struct WordClampView {
    unsigned short prefix;
    short value;
} WordClampView;

void ClampWordNonnegative(WordClampView *object)
{
    if (object->value < 0)
        object->value = 0;
}
