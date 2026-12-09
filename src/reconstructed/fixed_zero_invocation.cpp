struct FixedObject { void Method(long); };
void InvokeFixedZero(void)
{
 ((FixedObject *)0xd0595c)->Method(0);
}
