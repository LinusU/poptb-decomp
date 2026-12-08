long CircularWordDistance(short first, short second)
{
    long distance = (long)first - (long)second;

    if (distance < 0) {
        distance = -distance;
    }
    if (distance > 0x400) {
        distance = 0x800 - distance;
    }
    return distance;
}
