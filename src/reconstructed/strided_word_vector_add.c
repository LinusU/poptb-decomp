void AddStridedWordVector(short *source, short *destination)
{
    destination[0] += source[0];
    destination[2] += source[1];
    destination[1] += source[2];
}
