struct StreamFieldObject {
 unsigned char gap[0xc];
 unsigned long fieldc;
 unsigned long GetFieldC();
};
unsigned long StreamFieldObject::GetFieldC()
{
 return fieldc;
}
