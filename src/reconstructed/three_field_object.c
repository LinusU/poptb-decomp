struct ThreeFieldObject {
    long values[3];
    ThreeFieldObject *InitializeCopy(long *source,long second);
};

ThreeFieldObject *ThreeFieldObject::InitializeCopy(long *source,long second)
{
    values[0]=source[0];
    values[1]=second;
    values[2]=0;
    return this;
}
