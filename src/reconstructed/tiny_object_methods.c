struct Field8Object{unsigned char gap[8];void *GetField8();};
void *Field8Object::GetField8(){return (void *)((unsigned char *)this+8);}
struct Counter24Object{unsigned char gap[0x24];unsigned long count;void Increment();};
void Counter24Object::Increment(){count++;}
struct Vtable58f0f8Object{void Initialize();};
void Vtable58f0f8Object::Initialize(){*(unsigned long *)this=0x58f0f8;}
struct Vtable58f690Object{void Initialize();};
void Vtable58f690Object::Initialize(){*(unsigned long *)this=0x58f690;}
