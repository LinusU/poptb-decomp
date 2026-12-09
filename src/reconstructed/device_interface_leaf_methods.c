class DeviceInterfaceLeafObject {
    long field0;
    long field4;
    long field8;
    unsigned char padding[0x24];
    long field30;
public:
    long Error0A();
    long GetField4();
    void OrField8(long bits);
    void ClearField8(long bits);
    long Error8A(long first,long second);
    long Error4A(long value);
    long Error8B(long first,long second);
    long Zero0();
    long Error0B();
    void Empty8(long first,long second);
    void Empty4(long value);
    long Error4B(long value);
    long Error4C(long value);
    long Error8C(long first,long second);
    long Error8D(long first,long second);
    long Error8E(long first,long second);
    long Error16(long first,long second,long third,long fourth);
    long Error8F(long first,long second);
    long Error12(long first,long second,long third);
    long Error8G(long first,long second);
    long GetField30();
};

long DeviceInterfaceLeafObject::Error0A(){return -1;}
long DeviceInterfaceLeafObject::GetField4(){return field4;}
void DeviceInterfaceLeafObject::OrField8(long bits){field8|=bits;}
void DeviceInterfaceLeafObject::ClearField8(long bits){field8&=~bits;}
long DeviceInterfaceLeafObject::Error8A(long first,long second){return -1;}
long DeviceInterfaceLeafObject::Error4A(long value){return -1;}
long DeviceInterfaceLeafObject::Error8B(long first,long second){return -1;}
long DeviceInterfaceLeafObject::Zero0(){return 0;}
long DeviceInterfaceLeafObject::Error0B(){return -1;}
void DeviceInterfaceLeafObject::Empty8(long first,long second){}
void DeviceInterfaceLeafObject::Empty4(long value){}
long DeviceInterfaceLeafObject::Error4B(long value){return -1;}
long DeviceInterfaceLeafObject::Error4C(long value){return -1;}
long DeviceInterfaceLeafObject::Error8C(long first,long second){return -1;}
long DeviceInterfaceLeafObject::Error8D(long first,long second){return -1;}
long DeviceInterfaceLeafObject::Error8E(long first,long second){return -1;}
long DeviceInterfaceLeafObject::Error16(long first,long second,long third,long fourth){return -1;}
long DeviceInterfaceLeafObject::Error8F(long first,long second){return -1;}
long DeviceInterfaceLeafObject::Error12(long first,long second,long third){return -1;}
long DeviceInterfaceLeafObject::Error8G(long first,long second){return -1;}
long DeviceInterfaceLeafObject::GetField30(){return field30;}
