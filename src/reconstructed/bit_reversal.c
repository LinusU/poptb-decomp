unsigned long ReverseBits(unsigned long value, long width)
{
    unsigned long result;
    unsigned long bit;

    result = 0;
    do {
        bit = value & 1;
        --width;
        value >>= 1;
        result |= bit;
        result += result;
    } while (width > 0);
    return result >> 1;
}
