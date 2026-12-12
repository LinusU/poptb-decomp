struct StartupPoint { int x, y; };
extern "C" {
__declspec(dllimport) int __stdcall ClientToScreen(void *, StartupPoint *);
__declspec(dllimport) int __stdcall SetCursorPos(int, int);
}
extern int centerCursor, cursorLocked;
extern void *gameWindow;
struct StartupDisplay {
    void Reset();
    void Begin();
    void End();
};
extern StartupDisplay *startupDisplay;
extern void PrepareDisplayReset(), FinishDisplayReset();
int ResetStartupDisplay()
{
    if (centerCursor && !cursorLocked) {
        StartupPoint point = {0, 0};
        ClientToScreen(gameWindow, &point);
        SetCursorPos(point.x + 320, point.y + 240);
    }
    PrepareDisplayReset();
    startupDisplay->Reset();
    FinishDisplayReset();
    startupDisplay->Begin();
    startupDisplay->End();
    return 0;
}

extern unsigned char image_data[];
#define pendingPoint image_data[0x89bb67-0x402000]
#define applyPoint image_data[0x89ce3e - 0x402000]
#define pendingX (*(unsigned short *)&image_data[0x89bb63-0x402000])
#define pendingY (*(unsigned short *)&image_data[0x89bb65-0x402000])
#define currentX (*(short *)&image_data[0x89915b-0x402000])
#define currentY (*(short *)&image_data[0x89915d-0x402000])
extern StartupPoint lastPoint;
extern void SetInputPoint(StartupPoint *);
void UpdateStartupPoint()
{
    if (pendingPoint) {
        pendingPoint = 0;
        currentX = pendingX;
        currentY = pendingY;
        lastPoint.x = pendingX;
        lastPoint.y = pendingY;
        applyPoint = 1;
    }
    if (applyPoint) {
        applyPoint = 0;
        StartupPoint point;
        point.x = currentX;
        point.y = currentY;
        SetInputPoint(&point);
    }
}

extern unsigned char inputRead, inputCountdown, keyState[], previousKeyState[];
extern int watchedKey, lastKey;
extern StartupPoint *ReadInputPoint();
extern void PollInput(void *, int, int);
extern char inputState[];
void PollStartupInput()
{
    inputRead = 0;
    StartupPoint *point = ReadInputPoint();
    lastPoint.x = point->x;
    lastPoint.y = point->y;
    PollInput(inputState, 0, 0);
    if (!inputRead && inputCountdown && !--inputCountdown &&
        keyState[watchedKey] && !previousKeyState[watchedKey]) {
        inputCountdown = 1;
        lastKey = watchedKey;
    }
}
