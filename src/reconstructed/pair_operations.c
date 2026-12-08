#pragma pack(push,1)
struct Triple40Object{unsigned char gap[0x40];unsigned long f40;unsigned long f44;unsigned long f48;};
struct PairObjectC{unsigned long a;unsigned long b;unsigned long c;unsigned long d;};struct PairValue{unsigned long a;unsigned long b;};
class PairTarget{public:void CopyPairToObjectField8(PairValue*);private:unsigned long gap0;unsigned long gap4;unsigned long f8;unsigned long fc;};
#pragma pack(pop)
void SetObjectTriple40(Triple40Object*o,unsigned long a,unsigned long b,unsigned long c){o->f48=a;o->f40=b;o->f44=c;}
void SetObjectPair(PairObjectC*o,unsigned long a,unsigned long b){o->a=a;o->b=b;}
unsigned long GetObjectWidth(PairObjectC*o){return o->c-o->a;}
unsigned long GetObjectHeight(PairObjectC*o){return o->d-o->b;}
void CopyObjectPairForward(PairObjectC*o){o->c=o->a;o->d=o->b;}
void PairTarget::CopyPairToObjectField8(PairValue*source){*(PairValue*)((char*)this+8)=*source;}
