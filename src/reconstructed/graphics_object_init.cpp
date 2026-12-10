struct GraphicsObject {
 void InvokeBaseInitialization();
 GraphicsObject *InitializeGraphicsObject();
};
GraphicsObject *GraphicsObject::InitializeGraphicsObject()
{
 InvokeBaseInitialization();
 *(void **)this=(void *)0x594580;
 *(long *)((char *)this+0x3c40)=0;
 *(long *)((char *)this+0x3c3c)=0;
 *(unsigned long *)((char *)this+0x3c44)=0x3f800000;
 return this;
}
