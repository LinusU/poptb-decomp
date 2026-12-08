class ObjectVtableLeaves {
public:
    void Method16f160(unsigned long *value);
    long Method16f200();
    long Method16f210();
    long Method16f290();
    void Method16f2a0(unsigned long,unsigned long);
    void Method16f2b0(unsigned long);
    unsigned long Method16f350();
private:
    unsigned char pad[0x30];
    unsigned long field_30;
};
void ObjectVtableLeaves::Method16f160(unsigned long *value){*value=0;}
long ObjectVtableLeaves::Method16f200(){return -1;}
long ObjectVtableLeaves::Method16f210(){return -1;}
long ObjectVtableLeaves::Method16f290(){return -1;}
void ObjectVtableLeaves::Method16f2a0(unsigned long,unsigned long){}
void ObjectVtableLeaves::Method16f2b0(unsigned long){}
unsigned long ObjectVtableLeaves::Method16f350(){return field_30;}
