extern "C" int sprintf(char *, const char *, ...);
extern unsigned char image_data[];
#define displayFlags (*(unsigned long *)&image_data[0x89c665 - 0x402000])
extern char saveName[], saveFormat[], saveStem[], firstExtension[], secondExtension[];
extern char saveState[];
extern void BuildSaveDirectory(char *, const char *, int);
extern void WriteStartupState(char *, char *, int, void *, int, int);

void SaveStartupState()
{
    char directory[272], second[272], first[272];
    if (displayFlags & 0x20000000) {
        displayFlags &= ~0x20000000;
        BuildSaveDirectory(directory, saveName, 0);
        sprintf(first, saveFormat, directory, saveStem, firstExtension);
        sprintf(second, saveFormat, directory, saveStem, secondExtension);
        WriteStartupState(first, second, 2, saveState, 0x125c, 0);
    }
}
