#include "registry.h"

extern "C" {
unsigned strlen(const char *);
int _strnicmp(const char *, const char *, unsigned);
char *strcpy(char *, const char *);
}

extern const char logonPath[], userNameValue[], rootNames[][22];
extern char logonName[];
extern unsigned long OpenRegistryKey(const char *, unsigned long);

// 0x000ffc20
void ReadLogonName()
{
    Registry settings;
    char value[64];
    logonName[0] = 0;
    if (!settings.openPath(logonPath)) {
        if (!settings.string(userNameValue, value, 8, 0))
            strcpy(logonName, value);
        settings.close();
    }
}

// 0x00129f00
int Registry::openPath(const char *path)
{
    if (key) close();
    clear();
    const char *child = 0;
    unsigned long root = 0;
    for (unsigned i = 0; rootNames[i][0]; ++i) {
        unsigned length = strlen(rootNames[i]);
        if (!_strnicmp(rootNames[i], path, length)) {
            root = 0x80000000 | i;
            child = path + length;
            break;
        }
    }
    if (!root) return -1;
    if (*child) ++child;
    key = OpenRegistryKey(child, root);
    return key ? 0 : -1;
}
