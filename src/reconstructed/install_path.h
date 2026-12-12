// VAs 0x89cc14 and 0x89cc15 are adjacent. The record name is inferred.
struct InstallPath {
    unsigned char drive;
    char directory[270];
};
extern InstallPath installPath;
