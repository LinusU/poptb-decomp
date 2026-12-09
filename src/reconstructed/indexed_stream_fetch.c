typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP3P(address) (*(long (__stdcall **)(long,long,long))(dta_58f150+((address)-0x58f150)))
class IndexedStreamObject {
 virtual long Method0();virtual long Method4();virtual long Method8();virtual long MethodC();
 virtual long Method10();virtual long Method14();virtual long Method18();virtual long Method1C();
 virtual long Method20();virtual long Method24();virtual long Method28();virtual long Method2C();
 virtual long Method30(long);
public:
 long field4;
 unsigned long *table;
 long handle;
 long FetchRecord(void *output,unsigned long index,long value);
};
long IndexedStreamObject::FetchRecord(void *output,unsigned long index,long value)
{
 if(handle==0)return -1;
 if(*table<index)return -1;
 if(value!=0&&Method30(value)!=0)return -1;
 FP3P(0xd0c92c)(handle,table[index],0);
 FP3P(0xd0c930)(handle,*(long *)output,0x28);
 return 0;
}
