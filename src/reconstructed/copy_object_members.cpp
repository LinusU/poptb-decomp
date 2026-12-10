struct CopyObjectBase {
 virtual void slot0();
 virtual void slot1(int);
};

struct CopyObject : CopyObjectBase {
 int field4;
 void *field8;
 void *CopyFrom(CopyObject *other);
 void *AppendByte(void *source);
 void CopyContent(void *, void *);
};

void *CopyObject::CopyFrom(CopyObject *other)
{
 if (this==other)
  return this;
 slot1(other->field4);
 CopyContent(field8,other->field8);
 return this;
}

void *CopyObject::AppendByte(void *source)
{
 if (*(char *)source!=0) {
   slot1(field4+1);
   char byte=*(char *)source;
   ((char *)field8)[field4-1]=byte;
 }
 return this;
}
