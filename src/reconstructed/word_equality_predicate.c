class WordRangePredicateObject {
public:
 long Method(long value);
};
long WordRangePredicateObject::Method(long value)
{
 return (unsigned long)(value-2)==0;
}
