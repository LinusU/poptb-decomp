typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP3P(address) (*(long (__stdcall **)(long,long,long))(dta_58f150+((address)-0x58f150)))
#define FIELD32(object,offset) (*(unsigned long *)((BYTE *)(object)+(offset)))
class AdjustedObjectWriter {
public:
 void WriteObject(void *input,unsigned long amount);
};
void AdjustedObjectWriter::WriteObject(void *input,unsigned long amount)
{
 unsigned long count=FIELD32(this,-0x20)-FIELD32(this,-0x24);
 unsigned long written;
 count=count<amount?count:amount;
 written=FP3P(0xd0c930)(FIELD32(this,4),(long)input,count);
 count=FIELD32(this,-0x24)+written;
 FIELD32(this,-0x24)=count;
 if(FIELD32(this,-0x20)<=count) {
  FIELD32(this,-0x10)|=2;
  input=(void *)((BYTE *)input+written);
  FIELD32(this,-4)=(unsigned long)input;
 }
}
class AdjustedStreamWriter {
public:
 void WriteBuffered(void *input,unsigned long amount);
};
void AdjustedStreamWriter::WriteBuffered(void *input,unsigned long amount)
{
 long count=(long)(FIELD32(this,-0x14)-FIELD32(this,0xc));
 long written=0;
 count=count<amount?count:amount;
 if(count>0)written=FP3P(0xd0c930)(FIELD32(this,4),(long)input,count);
 FIELD32(this,0xc)+=written;
}
class InnerResetTarget {
public:
 virtual long Method0();
};
class StreamResetObject {
public:
 long gap[14];
 unsigned long field38;
 long filler[4];
 InnerResetTarget *inner4c;
 long field50;
 long handle54;
 long field58;
 long field5c;
 void ResetStream();
};
void StreamResetObject::ResetStream()
{
 field38=0;
 field5c=0;
 FP3P(0xd0c92c)(handle54,field58,0);
 inner4c->Method0();
}
