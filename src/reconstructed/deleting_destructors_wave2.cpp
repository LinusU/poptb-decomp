// Scalar-deleting-destructor-shaped members: destroy, conditionally free, return this.

struct Obj12e100 {
 void Destroy();
 void *DeleteDtor(int flags);
};
extern void Tfree12e100(void *object);
void *Obj12e100::DeleteDtor(int flags)
{
 Destroy();
 if (flags&1)
   Tfree12e100(this);
 return this;
}

struct Obj14e210 {
 void Destroy();
 void *DeleteDtor(int flags);
};
extern void Tfree14e210(void *object);
void *Obj14e210::DeleteDtor(int flags)
{
 Destroy();
 if (flags&1)
   Tfree14e210(this);
 return this;
}

struct Obj14e330 {
 void Destroy();
 void *DeleteDtor(int flags);
};
extern void Tfree14e330(void *object);
void *Obj14e330::DeleteDtor(int flags)
{
 Destroy();
 if (flags&1)
   Tfree14e330(this);
 return this;
}

struct Obj1551e0 {
 void Destroy();
 void *DeleteDtor(int flags);
};
extern void Tfree1551e0(void *object);
void *Obj1551e0::DeleteDtor(int flags)
{
 Destroy();
 if (flags&1)
   Tfree1551e0(this);
 return this;
}

struct Obj155860 {
 void Destroy();
 void *DeleteDtor(int flags);
};
extern void Tfree155860(void *object);
void *Obj155860::DeleteDtor(int flags)
{
 Destroy();
 if (flags&1)
   Tfree155860(this);
 return this;
}

struct Obj156130 {
 void Destroy();
 void *DeleteDtor(int flags);
};
extern void Tfree156130(void *object);
void *Obj156130::DeleteDtor(int flags)
{
 Destroy();
 if (flags&1)
   Tfree156130(this);
 return this;
}

struct Obj156390 {
 void Destroy();
 void *DeleteDtor(int flags);
};
extern void Tfree156390(void *object);
void *Obj156390::DeleteDtor(int flags)
{
 Destroy();
 if (flags&1)
   Tfree156390(this);
 return this;
}

struct Obj156b90 {
 void Destroy();
 void *DeleteDtor(int flags);
};
extern void Tfree156b90(void *object);
void *Obj156b90::DeleteDtor(int flags)
{
 Destroy();
 if (flags&1)
   Tfree156b90(this);
 return this;
}

struct Obj158e20 {
 void Destroy();
 void *DeleteDtor(int flags);
};
extern void Tfree158e20(void *object);
void *Obj158e20::DeleteDtor(int flags)
{
 Destroy();
 if (flags&1)
   Tfree158e20(this);
 return this;
}

struct Obj159830 {
 void Destroy();
 void *DeleteDtor(int flags);
};
extern void Tfree159830(void *object);
void *Obj159830::DeleteDtor(int flags)
{
 Destroy();
 if (flags&1)
   Tfree159830(this);
 return this;
}

struct Obj16cee0 {
 void Destroy();
 void *DeleteDtor(int flags);
};
extern void Tfree16cee0(void *object);
void *Obj16cee0::DeleteDtor(int flags)
{
 Destroy();
 if (flags&1)
   Tfree16cee0(this);
 return this;
}

