typedef struct BitReader {
    unsigned char *cursor;
    unsigned long bits;
    long available;
} BitReader;

void __stdcall ConsumeBits(BitReader *reader,unsigned long count)
{
    reader->bits >>= count;
    reader->available -= count;
    if (reader->available < 8) {
        reader->bits |= (unsigned long)*reader->cursor++ << reader->available;
        reader->available += 8;
    }
}
