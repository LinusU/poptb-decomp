typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define FP1P(address) (*(long (__stdcall **)(long))(dta_58f150+((address)-0x58f150)))
#define FP2P(address) (*(long (__stdcall **)(long,long))(dta_58f150+((address)-0x58f150)))
#define FP3P(address) (*(long (__stdcall **)(long,long,long))(dta_58f150+((address)-0x58f150)))
#define FP5P(address) (*(long (__stdcall **)(long,long,long,long,long))(dta_58f150+((address)-0x58f150)))
#define FP6P(address) (*(long (__stdcall **)(long,long,long,long,long,long))(dta_58f150+((address)-0x58f150)))
#define FP7P(address) (*(long (__stdcall **)(long,long,long,long,long,long,long))(dta_58f150+((address)-0x58f150)))
class SeekResourceObject {
public:
 long field0;
 long field4;
 long field8;
 long SeekForward(long offset);
 long SeekRelative(long offset);
};
long SeekResourceObject::SeekForward(long offset)
{
 return FP3P(0xd0c92c)(field4,offset,1);
}
long SeekResourceObject::SeekRelative(long offset)
{
 long base=field8;
 return FP3P(0xd0c92c)(field4,offset+base,0)-base;
}
class GuardedHandleObject {
public:
 long gap[9];
 long handle24;
 void ReleaseHandle();
};
void GuardedHandleObject::ReleaseHandle()
{
 long handle=handle24;
 if(handle!=-1) {
  FP1P(0xd0c7b4)(handle);
  handle24=-1;
 }
}
class ExternalResourceObject {
 virtual long Method0();
 virtual long LayoutPadding1();
 virtual long LayoutPadding2();
 virtual long LayoutPadding3();
 virtual long Method10();
public:
 long field4;
 long field8;
 long fieldc;
 long field10;
 long InitializeResources(long name,long unused);
};
long ExternalResourceObject::InitializeResources(long name,long unused)
{
 fieldc=FP7P(0xd0c760)(name,0x80000000,1,0,3,0x10000000,0);
 if(fieldc==-1)goto fail;
 field10=FP6P(0xd0c738)(fieldc,0,2,0,0,0);
 if(field10==-1)goto fail;
 field8=FP5P(0xd0c730)(field10,4,0,0,0);
 if(field8!=0)return 0;
fail:
 Method10();
 return -1;
}
