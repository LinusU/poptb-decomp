short CountdownEightWords(void)
{
    long count;
    short *cursor;
    short value;

    cursor=(short *)0x955bd9;
    count=8;
    do{
        value=*cursor;
        if(value!=0){
            value--;
            *cursor=value;
        }
        cursor=(short *)((char *)cursor+10);
        count--;
    }while(count!=0);
    return value;
}
