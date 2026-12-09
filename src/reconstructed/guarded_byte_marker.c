struct LinkNode {unsigned char gap[0x1c];unsigned long limit;};
class MarkedStreamObject {
 virtual long Method0();virtual long Method4();virtual long Method8();virtual long MethodC();
 virtual long Method10();virtual long Method14();virtual long Method18();virtual long Method1C();
 virtual long Method20();virtual long Method24();virtual long Method28();virtual long Method2C();
 virtual long Method30(long);
public:
 long field4;
 long field8;
 LinkNode *node;
 long MarkBytes(void **owner,unsigned long amount,long value);
};
long MarkedStreamObject::MarkBytes(void **owner,unsigned long amount,long value)
{
 if(node==0||node->limit<amount)goto failed;
 if(Method30(value)!=0)return -1;
 ((unsigned char *)*owner)[0x1b]|=0x40;
 return 0;
failed:
 return -1;
}
