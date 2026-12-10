struct ItemB10 {
 void Operation();
};
struct ObjB10 {
 void *items;
 void ForwardScaled(int index);
};
void ObjB10::ForwardScaled(int index)
{
 ItemB10 *it=(ItemB10 *)((char *)items+(index+(index+index*8)*4)*4);
 it->Operation();
}

struct ItemB30 {
 void Operation();
};
struct ObjB30 {
 void *items;
 void ForwardScaled(int index);
};
void ObjB30::ForwardScaled(int index)
{
 ItemB30 *it=(ItemB30 *)((char *)items+(index+(index+index*8)*4)*4);
 it->Operation();
}

struct ItemCF0 {
 int QueryOp();
};
struct ObjCF0 {
 void *items;
 int TestScaled(int index);
};
int ObjCF0::TestScaled(int index)
{
 ItemCF0 *it=(ItemCF0 *)((char *)items+(index+(index+index*8)*4)*4);
 return it->QueryOp()!=0;
}
