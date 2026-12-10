struct GuardInvokerBase {
 virtual void slot0();
 virtual void slot1(int);
};

struct GuardInvoker : GuardInvokerBase {
 void *field4;
 void *field8;
 void *fieldc;
 void *field10;
 void *Invoke(void *source);
};

void *GuardInvoker::Invoke(void *source)
{
 if (*(char *)source==0) {
   slot1(0);
   return this;
 }
 slot1(1);
 if (!field10) {
   char byte=*(char *)source;
   *(char *)field8=byte;
 }
 return this;
}
