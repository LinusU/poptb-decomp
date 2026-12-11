extern void TA9f(void *);
struct Obj769 {
 void *f0;
 void *f4;
 void *f8;
 void M();
};
void Obj769::M()
{
 TA9f(f8);
 f8=0;
 TA9f(f0);
 f0=0;
 TA9f(f4);
 f4=0;
}
