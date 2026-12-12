struct ConfigDefault {
    void *destination;
    unsigned long mask;
    unsigned long value;
    unsigned long unknown;
    unsigned short width;
    signed char kind;
    unsigned char flags;
};
extern ConfigDefault configDefaults[];

// PC RVA 0x0009a940
void ApplyConfigDefaults()
{
    for (int i = 0; configDefaults[i].kind != -1; ++i) {
        if (!(configDefaults[i].flags & 8)) continue;
        void *volatile dest = configDefaults[i].destination;
        switch (configDefaults[i].kind) {
        case 1:
            *(unsigned char *)dest = (unsigned char)configDefaults[i].value;
            break;
        case 2:
            *(unsigned short *)dest = (unsigned short)configDefaults[i].value;
            break;
        case 3:
            *(unsigned long *)dest = configDefaults[i].value;
            break;
        case 4:
            if (configDefaults[i].value & configDefaults[i].mask) {
                unsigned long *bits = (unsigned long *)dest;
                *bits |= configDefaults[i].mask;
            } else {
                unsigned long *bits = (unsigned long *)dest;
                *bits &= ~configDefaults[i].mask;
            }
            break;
        }
    }
}
