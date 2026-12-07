/*
 * Byte-exact reconstruction of the constant-true leaf at PC RVA 0x00002e20.
 *
 * The historical name and translation-unit boundary are not established. The
 * sole direct caller at PC RVA 0x000a515b discards the result, so the observed
 * contract is only that AL returns 1. See research/constant-true-predicate.md.
 */
unsigned char ConstantTruePredicate(void)
{
    return 1;
}
