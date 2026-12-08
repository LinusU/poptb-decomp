void SwapByteRanges(char *left,char *right,long count)
{
    if(left==right)return;
    while(count--!=0){
        char a=*left;
        char b=*right;
        *left++=b;
        *right++=a;
    }
}
