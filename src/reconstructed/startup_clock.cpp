extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
extern unsigned char image_data[];
#define FIELD(type, va) (*(type *)&image_data[(va) - 0x402000])
extern unsigned long sampleTick;
extern unsigned long lastTick;
extern unsigned long currentTick;
extern unsigned long deltaTick;
extern unsigned long accumulatedTick;
#define totalFrames FIELD(int, 0x89d184)
#define totalTurns FIELD(int, 0x897981)
extern int previousFrames;
extern int previousTurns;
#define frameRate FIELD(int, 0x5ca84c)
extern int turnRate;
extern int displayedRate;
extern int skipDelta;
#define clockMode FIELD(unsigned char, 0x88f000)
#define suppressRate FIELD(unsigned char, 0x96ead4)

void UpdateStartupClock()
{
    unsigned long now = GetTickCount();
    if (now >= sampleTick + 1000) {
        frameRate = totalFrames - previousFrames;
        if (frameRate < 0) frameRate = 0;

        previousFrames = totalFrames;
        turnRate = totalTurns - previousTurns;
        if (turnRate < 0) turnRate = 0;
        previousTurns = totalTurns;
        sampleTick = now;
        if (clockMode != 2 || !suppressRate) displayedRate = turnRate;
    }
    if (!skipDelta) {
        deltaTick = (now - lastTick) << 6;
        if (deltaTick > 0x1000000) deltaTick = 0x1000000;
        accumulatedTick += deltaTick;
    }
    currentTick = now;
    lastTick = now;
    skipDelta = 0;
}
