// Provisional PC names. The only observed instance field is a Win32 HKEY.
struct Registry {
    unsigned long key;
    Registry();
    ~Registry();
    int open(const char *path, int currentUser);
    int close();
    unsigned long size(const char *name);
    int type(const char *name);
    int read(const char *name, void *out, unsigned long bytes);
    int string(const char *name, char *out, unsigned long limit, const char *fallback);
    int number(const char *name, unsigned long *out);
    void clear();
    int openPath(const char *path);
};
