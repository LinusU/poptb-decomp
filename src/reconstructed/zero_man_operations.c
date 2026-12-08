long ThreeDwordsAreZero(long *object)
{
    long index;

    for(index=0;index<3;index++){
        if(object[index]!=0)return 0;
    }
    return 1;
}
