char *StoreDecimalTwoDigits(char *output,long value)
{
    *output++=(char)(value/10+'0');
    *output++=(char)(value%10+'0');
    return output;
}
