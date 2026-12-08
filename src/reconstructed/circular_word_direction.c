short CircularWordDirection(short first, short second)
{
    short result = 0;
    long difference = (long)first - (long)second;
    long magnitude;

    if (difference != 0) {
        if (difference >= 0) {
            magnitude = difference;
        } else {
            magnitude = -difference;
        }
        if (magnitude > 0x400) {
            if (difference < 0) {
                difference += 0x800;
            } else {
                difference -= 0x800;
            }
        }
        result = 1;
        if (difference < 0) {
            result = -1;
        }
    }
    return result;
}
