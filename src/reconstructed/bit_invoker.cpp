struct FlaggedObject {
 void MethodA(void *value);
 void MethodB(void *value);
};

struct BitInvoker {
 int field0;
 int field4;
 int field8;
 int fieldc;
 int field10;
 int field14;
 int field18;
 int field1c;
 int field20;
 int field24;
 int field28;
 void *field2c;
 void *field30;
 void Invoke(FlaggedObject *object);
};

void BitInvoker::Invoke(FlaggedObject *object)
{
 if (*(char *)((char *)object+0x18) & 0x80)
   object->MethodA(field2c);
 if (*(char *)((char *)object+0x18) & 0x8)
   object->MethodB(field30);
}
