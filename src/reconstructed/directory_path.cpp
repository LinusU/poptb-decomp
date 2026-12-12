extern "C" {
unsigned strlen(const char *);
int sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
char *strrchr(const char *, int);
}
extern char basePath[];
extern const char withSeparator[], plainPath[];
extern int DirectoryExists(const char *);
extern int CreatePathEntry(const char *);

// RVA 0x00125ca0
void SetBasePath(const char *path)
{
    unsigned length = strlen(path);
    if (length >= 260) return;
    if (path[length - 1] != '\\' && path[length - 1] != '/') {
        if (length + 1 >= 260) return;
        sprintf(basePath, withSeparator, path);
    } else {
        sprintf(basePath, plainPath, path);
    }
}

// RVA 0x00125d20
int EnsureDirectory(const char *path)
{
    char buffer[260];
    if (DirectoryExists(path)) return 0;
    strcpy(buffer, path);
    char *split;
    if (strrchr(buffer, '\\') > strrchr(buffer, '/'))
        split = strrchr(buffer, '\\');
    else
        split = strrchr(buffer, '/');
    int result = -1;
    if (split) {
        if (split[-1] == ':') ++split;
        char saved = *split;
        *split = 0;
        result = EnsureDirectory(buffer);
        if (!result) {
            *split = saved;
            if (CreatePathEntry(buffer)) return 0;
        }
    }
    return result;
}
