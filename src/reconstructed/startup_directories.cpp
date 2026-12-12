#include "install_path.h"

extern "C" int sprintf(char *, const char *, ...);
extern const char childFormat[], rootFormat[];
extern const char shotsDir[], saveDir[], attrDir[], soundDir[], levelsDir[];
extern unsigned char directoryError;
extern char *GetWorkingDirectory(char *, int);
extern void SetBasePath(const char *);
extern int EnsureDirectory(const char *);

static inline void FormatDirectory(char *path, int mode, const char *name)
{
    switch (mode) {
    case 0:
        sprintf(path, childFormat, installPath.drive, installPath.directory, name);
        break;
    case 1:
        sprintf(path, rootFormat, installPath.drive, installPath.directory);
        break;
    default:
        *path = 0;
    }
}

// RVA 0x000ffce0
void InitDirectories()
{
    char path[272];
    if (GetWorkingDirectory(path, 128)) SetBasePath(path);
    FormatDirectory(path, 1, 0);
    unsigned short error = (unsigned char)(EnsureDirectory(path) != 0);
    if (!error) {
        FormatDirectory(path, 0, shotsDir);
        error = (unsigned char)(EnsureDirectory(path) != 0);
    }
    if (!error) {
        FormatDirectory(path, 0, saveDir);
        error = (unsigned char)(EnsureDirectory(path) != 0);
    }
    if (!error) {
        FormatDirectory(path, 0, attrDir);
        error = (unsigned char)(EnsureDirectory(path) != 0);
    }
    if (!error) {
        FormatDirectory(path, 0, soundDir);
        error = (unsigned char)(EnsureDirectory(path) != 0);
    }
    if (!error) {
        FormatDirectory(path, 0, levelsDir);
        error = (unsigned char)(EnsureDirectory(path) != 0);
    }
    if (error) directoryError = 5;
}
