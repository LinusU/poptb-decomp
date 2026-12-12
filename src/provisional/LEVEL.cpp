#include "asset_io.h"

extern void GetPrimaryPath(unsigned char *, const unsigned char *, int);
extern void GetFallbackPath(unsigned char *, const unsigned char *, int);
extern void FormatPath(unsigned char *, const unsigned char *, ...);
extern void ReportReadError(int);

// The two loaders have the same frame and retry sequence. Keep both paths
// inline since the PC code contains a separate call sequence for each try.
#define READ_TABLE(getPath, file, destination) \
    getPath(directory, DATA_AT(0x59cd2c), 0); \
    FormatPath(path, DATA_AT(0x599b34), directory, DATA_AT(file)); \
    PrepareReadA(); \
    PrepareReadB(); \
    SetReadPath(DATA_AT(0x89cd23), path); \
    if (!ReadAsset(DATA_AT(0x89cd23), DATA_AT(destination), 0x0fffffff, &result)) \
        return

void LoadLevelTables()
{
    unsigned char path[0x110], directory[0x110];
    int result;
    READ_TABLE(GetPrimaryPath, 0x5a1e50, 0x89a00d);
    READ_TABLE(GetFallbackPath, 0x5a1e50, 0x89a00d);
    ReportReadError(0x1a);
}

void LoadObjectives()
{
    unsigned char path[0x110], directory[0x110];
    int result;
    READ_TABLE(GetPrimaryPath, 0x5a1e60, 0x89917b);
    READ_TABLE(GetFallbackPath, 0x5a1e60, 0x89917b);
    ReportReadError(0x1a);
}
