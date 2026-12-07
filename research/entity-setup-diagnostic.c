typedef unsigned char BYTE;
typedef long LONG;
typedef short SHORT;

extern LONG terrain_flags_5d45ac;
extern BYTE display_mode_895da4[4];
extern BYTE *entity_table_9bcd90;
extern LONG entity_count_9bcfd0;
extern BYTE *entity_recs_9bcfd4;

extern void *MemAlloc_526630(long);
extern void MemFree_526650(void *);

extern long *predptr;
void epred1(void){ *predptr &= -5; }
void epred2(void){ long *p = &terrain_flags_5d45ac; *p |= 4; *p &= -5; }

void EntitySetup(void)
{
    LONG n;
    BYTE *p;
    LONG m;
    BYTE *q;
    LONG neg;
    SHORT z;

    if ((display_mode_895da4[2] & 1) == 0) {
        if ((terrain_flags_5d45ac & 0x4) == 0) {
            entity_table_9bcd90 = (BYTE *)MemAlloc_526630(0x80000);
            entity_recs_9bcfd4 = (BYTE *)MemAlloc_526630(0x28000);
            terrain_flags_5d45ac |= 0x4;
        }
        p = entity_table_9bcd90;
        n = 0x10000;
        neg = -1;
        do {
            *(LONG *)(p + 4) = neg;
            p += 8;
            n--;
        } while (n != 0);
        q = entity_recs_9bcfd4;
        m = 0x4000;
        z = 0;
        do {
            *(LONG *)q = neg;
            q += 0xa;
            *(LONG *)(q - 6) = neg;
            *(SHORT *)(q - 2) = z;
            m--;
        } while (m != 0);
        entity_count_9bcfd0 = 0;
    } else {
        if ((terrain_flags_5d45ac & 0x4) != 0) {
            MemFree_526650(entity_table_9bcd90);
            MemFree_526650(entity_recs_9bcfd4);
            terrain_flags_5d45ac &= ~0x4;
        }
    }
}
