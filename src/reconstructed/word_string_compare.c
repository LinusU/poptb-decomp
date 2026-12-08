int CompareWordStrings(const unsigned short *left,const unsigned short *right)
{
    int result=0;

    while((result=(int)(*left-*right))==0&&*right!=0){
        left++;
        right++;
    }
    if(result<0)result=-1;
    else if(result>0)result=1;
    return result;
}
