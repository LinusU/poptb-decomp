#include "registry.h"

extern "C" {
__declspec(dllimport) int __stdcall MessageBoxW(void *, const unsigned short *, const unsigned short *, unsigned);
int toupper(int);
char *strcpy(char *, const char *);
}

extern const char *installKey;
extern const char rateName[], driveName[], directoryName[], defaultDirectory[];
extern const unsigned short installPrompt[], gameTitle[];
extern unsigned char frameLimit;
// VAs 0x89cc14 and 0x89cc15 are adjacent. The record name is inferred.
struct InstallPath {
    char drive;
    char directory[270];
};
extern InstallPath installPath;

// 0x000a42a0
int ReadStartupSettings()
{
    int found = 0;
    Registry settings;
    unsigned long rate;
    char drive[8];

    frameLimit = 40;
    if (!settings.open(installKey, 0) && !settings.number(rateName, &rate)) {
        if (rate < 12) rate = 12;
        if (rate > 60) rate = 60;
        frameLimit = (unsigned char)rate;
    }
    if (!settings.open(installKey, 0)) {
        if (!settings.string(driveName, drive, sizeof(drive), 0)) {
            installPath.drive = (char)toupper(drive[0]);
            if (!settings.string(directoryName, installPath.directory, sizeof(installPath.directory), 0)) {
                if (*installPath.directory == '\\' || *installPath.directory == '/') {
                    char *p = installPath.directory;
                    while (*p) {
                        char *next = p + 1;
                        *p = *next;
                        p = next;
                    }
                }
                found = 1;
            }
        }
        settings.close();
    }
    if (!found) {
        if (MessageBoxW(0, installPrompt, gameTitle, 4) == 7) return 0;
        installPath.drive = 'C';
        strcpy(installPath.directory, defaultDirectory);
    }
    return 1;
}
