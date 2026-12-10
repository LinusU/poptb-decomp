struct FieldObject {
 unsigned char data[0x24];
 long field24;
 void InvokeBaseOperation();
 long InvokeFieldOperation();
};
long FieldObject::InvokeFieldOperation()
{
 InvokeBaseOperation();
 return field24;
}
