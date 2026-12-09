typedef unsigned char BYTE;
extern BYTE relation_mask_table[];

typedef struct RelationObject {
    BYTE gap[0x2f];
    signed char type;
} RelationObject;

BYTE TestObjectRelation(RelationObject *left,RelationObject *right)
{
    signed char first=right->type;
    signed char second;

    if(first==-1)goto invalid;
    second=left->type;
    if(second==-1)goto invalid;
    if(second!=first)return relation_mask_table[first]&(1<<second);
    else return 1;
invalid:
    return 1;
}
