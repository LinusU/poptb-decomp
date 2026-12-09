#pragma pack(push,1)
typedef struct Object25200 {
    unsigned short word0;
    unsigned short word2;
    unsigned short word4;
    unsigned short word6;
    long field8;
    long fieldc;
    long field10;
    long field14;
    long field18;
    char pad1c[7];
    long field23;
    long field27;
    long field2b;
    long field2f;
} Object25200;
#pragma pack(pop)
extern unsigned char dta_58f150[];
#define WV(ofs) (*(unsigned short *)(dta_58f150 + (ofs)))
Object25200* __fastcall probe(Object25200*self)
{
    long zero=0;
    self->word0=(unsigned short)zero;
    self->field2f=zero;
    self->word2=(unsigned short)zero;
    self->field2b=zero;
    self->field27=zero;
    self->field23=zero;
    self->word4=WV(0x89c6cf - 0x58f150);
    self->word6=WV(0x89c6d1 - 0x58f150);
    self->field10=zero;
    self->field8=zero;
    self->fieldc=zero;
    self->field18=zero;
    return self;
}
