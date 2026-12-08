class TripleObject {
public:
    TripleObject *InitializeTriple(unsigned long first, unsigned long second, unsigned long third);
    TripleObject *ZeroTriple();
    TripleObject *InitializeTripleAgain(unsigned long first, unsigned long second, unsigned long third);
private:
    unsigned long field_00;
    unsigned long field_04;
    unsigned long field_08;
};
TripleObject *TripleObject::InitializeTriple(unsigned long first, unsigned long second, unsigned long third)
{
    field_00 = first;
    field_04 = second;
    field_08 = third;
    return this;
}
TripleObject *TripleObject::ZeroTriple()
{
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
    return this;
}
TripleObject *TripleObject::InitializeTripleAgain(unsigned long first, unsigned long second, unsigned long third)
{
    field_00 = first;
    field_04 = second;
    field_08 = third;
    return this;
}
