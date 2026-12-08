void NormalizeDigitString(char *text)
{
    while(*text) {
        char value=*text;
        if(value>='0'&&value<='9') {
            *text=value-'0';
            text++;
        } else if(value==';') {
            char *destination=text;
            do {
                *destination=destination[1];
                destination++;
            } while(*destination);
        } else text++;
    }
}
