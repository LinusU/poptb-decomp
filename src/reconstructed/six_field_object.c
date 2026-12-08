struct SixFieldObject {
    long values[6];
    SixFieldObject *InitializeZero();
    SixFieldObject *InitializeLeading(long first,long second,long third);
    SixFieldObject *InitializeTrailing(long first,long second,long third);
    void CopyFrom(SixFieldObject *source);
};

SixFieldObject *SixFieldObject::InitializeZero()
{
    values[0]=0;
    values[1]=0;
    values[2]=0;
    values[3]=0;
    values[4]=0;
    values[5]=0;
    return this;
}

SixFieldObject *SixFieldObject::InitializeLeading(long first,long second,long third)
{
    values[0]=first;
    values[1]=second;
    values[2]=third;
    values[3]=0;
    values[4]=0;
    values[5]=0;
    return this;
}

SixFieldObject *SixFieldObject::InitializeTrailing(long first,long second,long third)
{
    values[0]=0;
    values[1]=0;
    values[2]=0;
    values[3]=first;
    values[4]=second;
    values[5]=third;
    return this;
}

void SixFieldObject::CopyFrom(SixFieldObject *source)
{
    values[0]=source->values[0];
    values[1]=source->values[1];
    values[2]=source->values[2];
    values[3]=source->values[3];
    values[4]=source->values[4];
    values[5]=source->values[5];
}
