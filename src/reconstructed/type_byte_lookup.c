typedef unsigned char BYTE;

typedef struct TypeByteStorage {
    BYTE observed_gap_before_entries[0x1a5064];
    BYTE entries[1];
    BYTE observed_gap_before_flags[0x2f6117];
    BYTE mode_flags;
} TypeByteStorage;

extern TypeByteStorage type_byte_storage;

typedef struct TypeObject {
    BYTE gap[0x2b];
    BYTE type;
} TypeObject;

BYTE LookupTypeByte(TypeObject *object)
{
    if((type_byte_storage.mode_flags&2)!=0) {
        BYTE type=object->type;
        if(type==7)return 0x27;
        return type_byte_storage.entries[50*type];
    }
    return type_byte_storage.entries[50*object->type];
}
