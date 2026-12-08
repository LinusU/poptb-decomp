#pragma pack(push, 1)
typedef struct GuardedWordObject {
    unsigned char observed_prefix[0x41];
    short word_41;
    unsigned char observed_middle[0x5b];
    unsigned char byte_9e;
} GuardedWordObject;

typedef struct GuardedWordPeer {
    unsigned char observed_prefix[0x06];
    unsigned char flags_06;
} GuardedWordPeer;
#pragma pack(pop)

long GetGuardedObjectWord(GuardedWordObject *object, GuardedWordPeer *peer)
{
    long result;
    long kind;

    result = object->word_41;
    kind = object->byte_9e;
    if (kind >= 13 && kind <= 14 && (peer->flags_06 & 0x80))
        result = 0;
    return result;
}
