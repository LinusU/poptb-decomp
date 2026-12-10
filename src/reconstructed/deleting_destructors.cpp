extern unsigned char image_data[];
extern void FinalReleaseA(void *);
extern void FinalReleaseB(void *);
extern void FinalReleaseC(void *);
extern void FinalReleaseD(void *);

struct DeletableObjectA {
 void *DeleteSelf(int flags);
};
struct DeletableObjectB {
 void *DeleteSelf(int flags);
};
struct DeletableObjectC {
 void *DeleteSelf(int flags);
};
struct DeletableObjectD {
 void *DeleteSelf(int flags);
};

void *DeletableObjectA::DeleteSelf(int flags)
{
 *(void ***)this=(void **)(image_data+(0x58f0f8-0x402000));
 if (flags&1)
  FinalReleaseA(this);
 return this;
}

void *DeletableObjectB::DeleteSelf(int flags)
{
 *(void ***)this=(void **)(image_data+(0x591cd8-0x402000));
 if (flags&1)
  FinalReleaseB(this);
 return this;
}

void *DeletableObjectC::DeleteSelf(int flags)
{
 *(void ***)this=(void **)(image_data+(0x593070-0x402000));
 if (flags&1)
  FinalReleaseC(this);
 return this;
}

void *DeletableObjectD::DeleteSelf(int flags)
{
 *(void ***)this=(void **)(image_data+(0x593e60-0x402000));
 if (flags&1)
  FinalReleaseD(this);
 return this;
}
