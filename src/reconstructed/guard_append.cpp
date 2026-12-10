struct GuardAppendBase {
 virtual void slot0();
 virtual void slot1(int);
};

struct GuardAppend : GuardAppendBase {
 int field4;
 void *field8;
 void *fieldc;
 void *field10;
 void *AppendByte(void *source);
};

void *GuardAppend::AppendByte(void *source)
{
 if (*(char *)source!=0) {
   slot1(field4+1);
   if (!field10) {
     char byte=*(char *)source;
     ((char *)field8)[field4-1]=byte;
   }
 }
 return this;
}
