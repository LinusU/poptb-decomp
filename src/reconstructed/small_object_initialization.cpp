struct SmallInitObject{char data[0x14];long field14;char rest[0x38];long field50;};
void InitializeSmallObject(SmallInitObject *object)
{
 object->field50=0x5e3830;
 object->field14=1;
}
