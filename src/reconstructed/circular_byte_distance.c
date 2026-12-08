long CircularByteDistance(long first, long second)
{
    long distance;

    distance = second - first;
    if (distance < 0)
        distance = first - second;
    if (distance > 0x80)
        distance = 0x100 - distance;
    return distance;
}
