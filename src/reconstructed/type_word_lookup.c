typedef unsigned char BYTE;

typedef struct TypeWordStorage {
    BYTE observed_gap[0x1a524e];
    short entries[1];
} TypeWordStorage;

extern TypeWordStorage type_word_storage;

typedef struct TypeObject {
    BYTE gap[0x2b];
    BYTE type;
} TypeObject;

long LookupTypeWord(TypeObject *object)
{
    return type_word_storage.entries[38*object->type];
}
