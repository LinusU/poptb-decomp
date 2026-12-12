extern volatile unsigned char startupMode;
extern signed char localPlayer;
extern unsigned short modeFlags;
extern int modeParameter;
extern void SendMode(int, int, int);
extern void ApplyPlayerMode(void *, void *);
extern void SetupModeA(), SetupModeB(), FinishMode();
extern unsigned char playerRecords[][3173], modeData[];
void UpdateStartupMode()
{
    if (startupMode == 9) {
        SendMode(108, (modeFlags & 0x100) != 0, modeParameter);
        ApplyPlayerMode(playerRecords[localPlayer], modeData);
        FinishMode();
    } else if (startupMode == 7) {
        SetupModeA();
        SetupModeB();
        FinishMode();
    }
}

struct PaletteCycle {
    int initial;
    unsigned char indices[12];
    unsigned char destination;
    signed char count, index;
    unsigned char flags;
};
extern PaletteCycle paletteCycles[];
extern int paletteSlots[], paletteSource[], paletteOutput[];
void CycleStartupPalette()
{
    for (PaletteCycle *p = paletteCycles; !(p->flags & 1); ++p) {
        if (!p->count) continue;
        if (++p->index >= p->count) p->index = 0;
        int source = p->indices[p->index];
        paletteSlots[p->destination] = source != p->destination ? paletteSlots[source] : p->initial;
        paletteOutput[p->destination] = paletteSource[source];
    }
}
