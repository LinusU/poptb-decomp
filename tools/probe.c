int main(void)
{
    volatile unsigned long value = 42UL;
    return value == 42UL ? 0 : 1;
}
