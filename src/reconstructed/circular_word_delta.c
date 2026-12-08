long CircularWordDelta(unsigned long first,unsigned long second)
{
    long difference=(long)(first&0xffff)-(long)(second&0xffff);
    long magnitude;
    if(difference<0) {
        magnitude=difference;
        magnitude=-magnitude;
    } else magnitude=difference;
    if(magnitude&0x8000) {
        if(difference>0)return magnitude-0x10000;
        return 0x10000-magnitude;
    }
    return difference;
}
