#include "registry.h"

typedef unsigned long DWORD;
extern "C" {
__declspec(dllimport) long __stdcall RegQueryValueExA(DWORD, const char *, DWORD *, DWORD *, void *, DWORD *);
__declspec(dllimport) long __stdcall RegOpenKeyA(DWORD, const char *, DWORD *);
__declspec(dllimport) long __stdcall RegCloseKey(DWORD);
char *strncpy(char *, const char *, unsigned);
char *strcpy(char *, const char *);
}
extern DWORD CreateRegistryKey(const char *, DWORD, int);
extern const char bullfrogKey[];

// 0x0012a2e0
int Registry::string(const char *name, char *out, DWORD limit, const char *fallback)
{
    DWORD bytes = !limit ? size(name) : limit;
    int kind = type(name);
    if (kind != -1 && (kind == 1 || kind == 2) && !read(name, out, bytes))
        return 0;
    if (!fallback) return -1;
    if (limit) strncpy(out, fallback, limit);
    else strcpy(out, fallback);
    return -1;
}

// 0x00129e80
int Registry::open(const char *path, int currentUser)
{
    if (key) close();
    DWORD root;
    if (currentUser)
        root = CreateRegistryKey(bullfrogKey, 0x80000001, 0);
    else
        root = CreateRegistryKey(bullfrogKey, 0x80000002, 0);
    if (!root) return -1;
    if (path) {
        key = CreateRegistryKey(path, root, 0);
        RegCloseKey(root);
    } else {
        key = root;
    }
    return key ? 0 : -1;
}

// 0x0012a390. Preserve the observed type codes, including type 6.
int Registry::number(const char *name, DWORD *out)
{
    DWORD value;
    if (!read(name, &value, sizeof(value))) {
        switch (type(name)) {
        case 4:
        case 5:
            *out = value;
            return 0;
        case 6: {
            DWORD swapped = value;
            __asm {
                mov eax, swapped
                bswap eax
                mov swapped, eax
            }
            *out = swapped;
            return 0;
        }
        }
    }
    return -1;
}

// 0x0012a410
int Registry::type(const char *name)
{
    DWORD child, kind;
    if (!RegQueryValueExA(key, name, 0, &kind, 0, 0)) return kind;
    if (!RegOpenKeyA(key, name, &child)) {
        RegCloseKey(child);
        return -2;
    }
    return -1;
}

// 0x0012a0e0
int Registry::read(const char *name, void *out, DWORD bytes)
{
    if (!name || !key) return -1;
    DWORD kind = 0;
    return RegQueryValueExA(key, name, 0, &kind, out, &bytes) ? -1 : 0;
}
