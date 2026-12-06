typedef unsigned char BYTE;
typedef short SHORT;
typedef unsigned short WORD;
typedef long LONG;

typedef struct {
    BYTE active;
    BYTE type;
    BYTE radius;
    BYTE max_radius;
    union {
        struct { BYTE ring; BYTE side; } c;
        SHORT angle;
    } u;
    SHORT pos;
    SHORT end;
    SHORT step;
} RingState;

BYTE ringarea[0x49090d + 16 * 12 + 32 * 4] = { 1 };
#define rings ((RingState *)(ringarea + 0x49090d))
typedef struct { SHORT first; SHORT second; } RingInfo;
#define ringtab ((RingInfo *)(ringarea + 0x49090d + 16 * 12))

int ctx0(int a){
int x=0;
 x += (a >> 0) ^ 0;
 x += (a >> 1) ^ 7;
 x += (a >> 2) ^ 14;
 x += (a >> 3) ^ 21;
 x += (a >> 4) ^ 28;
 x += (a >> 0) ^ 35;
 x += (a >> 1) ^ 42;
 x += (a >> 2) ^ 49;
 return x;
}
int pre0(int a){
int x=a;
 if (x & 1) x += 1; else x ^= 0;
 if (x & 2) x += 2; else x ^= 1;
 if (x & 4) x += 3; else x ^= 2;
 if (x & 8) x += 4; else x ^= 3;
 if (x & 16) x += 5; else x ^= 4;
 if (x & 32) x += 6; else x ^= 5;
 if (x & 64) x += 7; else x ^= 6;
 if (x & 128) x += 8; else x ^= 7;
 if (x & 1) x += 9; else x ^= 8;
 if (x & 2) x += 10; else x ^= 9;
 if (x & 4) x += 11; else x ^= 10;
 if (x & 8) x += 12; else x ^= 11;
 if (x & 16) x += 13; else x ^= 12;
return x;
}
int extra501(int a){ int x=0;
 x += (a >> 0) ^ 501;
 x += (a >> 1) ^ 508;
 x += (a >> 2) ^ 515;
 x += (a >> 3) ^ 522;
 x += (a >> 4) ^ 529;
 x += (a >> 0) ^ 536;
 x += (a >> 1) ^ 543;
 x += (a >> 2) ^ 550;
 x += (a >> 3) ^ 557;
 x += (a >> 4) ^ 564;
 x += (a >> 0) ^ 571;
 x += (a >> 1) ^ 578;
 x += (a >> 2) ^ 585;
 return x;
}
BYTE BeginCellRing(BYTE type, SHORT angle, BYTE first, BYTE last)
{
    BYTE found;
    BYTE handle;
    RingState *s;
    BYTE typecopy;
    typecopy = type;
    found = 0;
    handle = 1;
    s = rings + 1;
    for (;;) {
        if (s->active == 0) {
            found = 1;
            break;
        }
        handle++;
        s++;
        if (handle >= 16)
            break;
    }
    if (found != 0) {
        s->active = 1;
        s->type = typecopy;
        if (first > 31) first = 31;
        if (first > last) last = first;
        if (last > 31) last = 31;
        angle &= 0x7ff;
        switch (typecopy) {
        case 1:
            s->u.c.ring = first;
            s->radius = first;
            s->max_radius = last;
            s->pos = 0;
            s->u.c.side = 3;
            break;
        case 2:
        {
            int r;
            s->radius = first;
            s->max_radius = last;
            s->u.angle = angle;
            r = s->radius;
            s->pos = 0;
            s->end = ringtab[r].second * 2 + ringtab[r].first;
            s->step = ((ringtab[r].second * s->u.angle) / 2048) * 2 + ringtab[r].first;
            break;
        }
        }
    }
    return found ? handle : 0;
}
int ctx200(int a){
int x=0;
 x=x*3+200;
 x=x*4+201;
 x=x*5+202;
 x=x*6+203;
 x=x*7+204;
 x=x*8+205;
 x=x*9+206;
 x=x*10+207;
 return x;
}
