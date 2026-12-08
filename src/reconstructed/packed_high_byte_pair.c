unsigned short PackHighBytePair(unsigned short *input)
{
    unsigned char bytes[2];

    bytes[0] = (unsigned char)((input[0] >> 8) & 0xfe);
    bytes[1] = (unsigned char)((input[1] >> 8) & 0xfe);
    return *(unsigned short *)bytes;
}
