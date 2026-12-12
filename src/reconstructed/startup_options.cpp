#include "install_path.h"

extern "C" {
int _stricmp(const char *, const char *);
int toupper(int);
int atoi(const char *);
char *strcpy(char *, const char *);
}

extern char **gameArgs;
extern unsigned short gameArgCount;
extern const char hardDriveOption[], nameOption[], noConfigOption[], levelOption[];
extern const char screenResOption[], fpOption[], allResOption[], mouseOption[];
extern const char noGammaOption[], debugOption[];
extern unsigned char levelByte;
extern char playerName[];
extern unsigned long configFlags, displayFlags, videoFlags, levelFlags;
extern unsigned short startLevel, screenWidth, screenHeight;
extern int frameRateMouse, noGamma;

// RVA 0x000a5310. Preserve the argument consumption and buffer sizes of the PC build.
void ParseStartupOptions(unsigned char phase)
{
    char option[128];
    for (int i = 1; i < gameArgCount; ++i) {
        char *arg = gameArgs[i];
        if (*arg == '-' || *arg == '/')
            strcpy(option, arg + 1);

        if (!_stricmp(hardDriveOption, option)) {
            if (phase == 2) {
                installPath.drive = gameArgs[++i][0];
                installPath.drive = (unsigned char)toupper(installPath.drive);
                if (installPath.drive < 'A' || installPath.drive > 'Z') installPath.drive = 'C';
            }
        } else if (!_stricmp(nameOption, option)) {
            strcpy(playerName, gameArgs[++i]);
        } else if (!_stricmp(noConfigOption, option)) {
            configFlags |= 0x20000000;
        } else if (!_stricmp(levelOption, option)) {
            levelFlags |= 1;
            startLevel = (unsigned short)atoi(gameArgs[++i]);
            levelByte = (unsigned char)startLevel;
        } else if (!_stricmp(screenResOption, option)) {
            displayFlags |= 0x80;
            screenWidth = (unsigned short)atoi(gameArgs[++i]);
            screenHeight = (unsigned short)atoi(gameArgs[++i]);
            atoi(gameArgs[++i]);
        } else if (!_stricmp(fpOption, option)) {
            displayFlags |= 0x1000000;
        } else if (!_stricmp(allResOption, option)) {
            videoFlags |= 4;
        } else if (!_stricmp(mouseOption, option)) {
            frameRateMouse = 1;
        } else if (!_stricmp(noGammaOption, option)) {
            noGamma = 1;
        } else if (!_stricmp(debugOption, option)) {
            videoFlags |= 0x400;
        }
    }
}
