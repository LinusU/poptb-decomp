extern "C" void *memset(void *, int, unsigned);
extern unsigned char image_data[];
#define keyState (&image_data[0x984591 - 0x402000])
#define previousKeyState (&image_data[0x984691 - 0x402000])
extern unsigned char modifierMask;
extern unsigned char startupKeys[256];
extern unsigned char keyMode;
extern int lastKey, inputA, inputB, inputC, inputD, inputE, inputF;
extern unsigned short modeFlags;
#define localPlayer (*(signed char *)&image_data[0x89c6f0-0x402000])
extern unsigned char playerRecords[][3173], keySource[];
extern void PollInput(void *, int, int);
extern void SetPlayerInput(int, void *);

void ResetStartupKeys()
{
    PollInput(keySource, 0, 0);
    memset(startupKeys, 0, sizeof(startupKeys));
    for (int i = 0; i < 256; ++i) {
        keyState[i] = 0;
        previousKeyState[i] = 1;
    }
    modifierMask = 0;
    if (keyState[42] && !previousKeyState[42]) modifierMask |= 1;
    if (keyState[54] && !previousKeyState[54]) modifierMask |= 2;
    if (keyState[29] && !previousKeyState[29]) modifierMask |= 4;
    if (keyState[157] && !previousKeyState[157]) modifierMask |= 8;
    if (keyState[56] && !previousKeyState[56]) modifierMask |= 16;
    if (keyState[184] && !previousKeyState[184]) modifierMask |= 32;
    lastKey = 0;
    inputA = 0;
    inputB = 0;
    inputC = 0;
    inputD = 0;
    inputE = 0;
    inputF = 0;
    int player = localPlayer;
    SetPlayerInput(0, playerRecords[player]);
    modeFlags &= ~0xc00;
    keyMode = 0;
}
