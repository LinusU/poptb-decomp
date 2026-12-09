#pragma pack(push,1)
typedef struct IndexedObject {
    unsigned char gap0[0x0c];
    unsigned char flagsc;
    unsigned char gapd[0x1d];
    unsigned char type2a;
} IndexedObject;

typedef struct ModeObject {
    unsigned char gap0[0x2c];
    unsigned char type2c;
    unsigned char gap2d[8];
    unsigned short flags35;
    unsigned char gap37[0x35];
    unsigned short word6c;
    unsigned short word6e;
    unsigned char byte70;
    unsigned char gap71[0x2b];
    unsigned short flags9c;
    unsigned char gap9e[9];
    unsigned char modea7;
} ModeObject;
#pragma pack(pop)

extern IndexedObject *indexed_objects[];

IndexedObject *GetIndexedObject(unsigned short index)
{
    IndexedObject *result = 0;

    if(index!=0) {
        IndexedObject *object = indexed_objects[index];
        if((object->flagsc&1)==0&&object->type2a!=0)result = object;
    }
    return result;
}

void SetObjectMode(ModeObject *object,long mode)
{
    unsigned short flags;

    if(object->type2c==4)return;
    flags = object->flags9c;
    if((flags&2)==0) {
        flags |= 2;
        object->flags35 &= 0xffdf;
        object->flags9c = flags;
        object->word6c = 0;
        object->word6e = 0;
    }
    if(mode>0)object->modea7 = (unsigned char)mode;
    else object->modea7 = 0x10;
}
