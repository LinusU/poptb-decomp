struct VtablePairObject {
    void *vtable;
    long state;
};

struct VtablePairObject *__fastcall InitializeVtable591b80Object(struct VtablePairObject *object)
{
    object->vtable=(void *)0x591b80;
    object->state=0;
    return object;
}

struct VtablePairObject *__fastcall InitializeVtable591db8Object(struct VtablePairObject *object)
{
    object->vtable=(void *)0x591db8;
    object->state=0;
    return object;
}
