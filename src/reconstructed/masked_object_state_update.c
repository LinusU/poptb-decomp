typedef unsigned long U;typedef unsigned short W;typedef unsigned char B;
typedef union StatePair{U dword;W words[2];} StatePair;
typedef struct StateObject{
    unsigned char pad[0x68];
    StatePair state;
    unsigned char pad6c[0x82-0x6c];
    unsigned char mode;
} StateObject;
void UpdateMaskedObjectState(StateObject *object,long *input)
{
    object->state.dword=*(U*)input;
    object->state.words[0]=(object->state.words[0]&0xfe00)+0x100;
    object->state.words[1]=(object->state.words[1]&0xfe00)+0x100;
    object->mode&=0xf0;
    object->mode&=0x0f;
}
void*harness[]={UpdateMaskedObjectState};
