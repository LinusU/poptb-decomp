struct ByteInvokerBase {
 virtual void slot0();
 virtual void slot1(int);
};

struct ByteInvoker : ByteInvokerBase {
 void *field4;
 void *field8;
 void *Invoke(void *source);
};

void *ByteInvoker::Invoke(void *source)
{
 if (*(char *)source==0) {
   slot1(0);
   return this;
 }
 slot1(1);
 char byte=*(char *)source;
 *(char *)field8=byte;
 return this;
}
