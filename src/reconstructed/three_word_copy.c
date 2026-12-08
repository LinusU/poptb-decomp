void CopyThreeWords(unsigned long *destination, const unsigned long *source)
{
    const unsigned long *in = source;
    unsigned long *out = destination;
    int remaining = 3;

    do {
        *out++ = *in++;
    } while (--remaining);
}
