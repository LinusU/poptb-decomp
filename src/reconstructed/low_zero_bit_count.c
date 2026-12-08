int __fastcall CountLowZeroBits(int value)
{
    int count;

    count = 0;
    while (!(value & 1)) {
        value >>= 1;
        ++count;
    }
    return count;
}
