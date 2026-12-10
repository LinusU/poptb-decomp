struct FieldOperation {
 long Perform(long value);
};
struct FieldOperationObject {
 long InvokeFieldOperationTest(long value);
};
long FieldOperationObject::InvokeFieldOperationTest(long value)
{
 FieldOperation *operation=*(FieldOperation **)((char *)this+0x20);
 if(operation==0)
  return 0x190;
 return operation->Perform(value)==0?-1:0;
}
