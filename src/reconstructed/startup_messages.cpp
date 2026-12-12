struct Message { unsigned long words[7]; };
extern "C" {
__declspec(dllimport) int __stdcall TranslateMessage(Message *);
__declspec(dllimport) long __stdcall DispatchMessageA(Message *);
__declspec(dllimport) int __stdcall PeekMessageA(Message *, void *, unsigned, unsigned, unsigned);
char *strncpy(char *, const char *, unsigned);
}

extern char startupText[64];
extern const char defaultStartupText[];
int SetStartupText(const char *text)
{
    if (text) strncpy(startupText, text, 64);
    else strncpy(startupText, defaultStartupText, 64);
    return 0;
}

extern int UsesTwoByteText();
extern void PrepareTwoByteText(unsigned short *);
void ConvertStartupText(char *dest, unsigned short *src)
{
    if (UsesTwoByteText()) {
        PrepareTwoByteText(src);
        while (*src) {
            if (*src & 0xff00) {
                *dest++ = (char)(*src >> 8);
                *dest++ = (char)*src;
            } else {
                *dest++ = (char)*src;
            }
            ++src;
        }
        *dest = 0;
    } else {
        while ((*dest++ = (char)*src++) != 0) {}
    }
}

extern void ResetStartupEvent(int);
extern int SubmitStartupEvent(void *, int, int, int, int);
extern char startupEvent[];
int SendStartupEvent(int first, int second)
{
    ResetStartupEvent(0);
    return SubmitStartupEvent(startupEvent, 0, first, second, 0);
}

void PumpStartupMessages()
{
    int remaining = 2000;
    Message message;
    while (PeekMessageA(&message, 0, 0, 0, 1)) {
        if (!remaining--) break;
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
}
