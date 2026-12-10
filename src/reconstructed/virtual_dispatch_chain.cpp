struct ReturnedObject {
 virtual void Slot0();
 virtual void Slot1();
 virtual void Slot2();
 virtual void Slot3();
 virtual void Slot4();
 virtual void Slot5();
 virtual void Slot6();
 virtual void Slot7();
 virtual void Slot8();
 virtual void Slot9();
 virtual void Slot10();
 virtual void InvokeWithValue(long value);
};
struct DispatchObject {
 virtual void Slot0();
 virtual void Slot1();
 virtual void Slot2();
 virtual void Slot3();
 virtual void Slot4();
 virtual void Slot5();
 virtual void Slot6();
 virtual void Slot7();
 virtual void Slot8();
 virtual void Slot9();
 virtual void Slot10();
 virtual void Slot11();
 virtual void Slot12();
 virtual void Slot13();
 virtual void Slot14();
 virtual void Slot15();
 virtual void Slot16();
 virtual void Slot17();
 virtual void Slot18();
 virtual void Slot19();
 virtual void Slot20();
 virtual void Slot21();
 virtual void Slot22();
 virtual void Slot23();
 virtual ReturnedObject *InvokeObject();
 void InvokeDispatchChain(long value);
};
void DispatchObject::InvokeDispatchChain(long value)
{
 *(long *)((char *)this+4)=0;
 InvokeObject()->InvokeWithValue(value);
}
