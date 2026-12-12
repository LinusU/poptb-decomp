#include "pc_data.h"
#include <string.h>

void SelectTablePointer(Byte *object)
{
    if (DWORD_AT(0x599920)) {
        DWORD_AT(0x599920) = 0;
        DWORD_AT(0x8957b5) = 0;
    }
    *(Byte **)(object + 0x28) = ADDRESS(0x894af5) + DWORD_AT(0x8957b5) * 128;
}

void MarkTerrainDirty()
{
    DWORD_AT(0x64f470) |= 2;
}

void SetTableWord(short row, short value, short column)
{
    if (row >= 0)
        ((short *)ADDRESS(0x6513f0))[row * 3 + column] = value;
}

void ClearTableBytes()
{
    Byte *record = ADDRESS(0x8a03e4);
    for (int left = 0x4000; left; record += 16, --left)
        record[12] = 0;
}

int CompareTableWords(unsigned short *left, unsigned short *right)
{
    unsigned short a = *left, b = *right;
    if (a == b)
        return 0;
    return a < b ? -1 : 1;
}

void SubtractDifferentType(Byte *object, Byte type, int amount)
{
    if (!(BYTE_AT(0x895da7) & 4) && object[0x2f] != type)
        *(unsigned short *)(object + 0x98) -= (unsigned short)amount;
}

void ClearBlockOrFlag()
{
    if (!(BYTE_AT(0x89c662) & 1))
        memset(ADDRESS(0x897997), 0, 60);
    else
        DWORD_AT(0x89c661) &= ~0x100;
}

int TestTypeTable(Byte *object)
{
    if ((ADDRESS(0x5a6f79)[object[0x2c] * 5] & 8) && !object[0xaf])
        return 1;
    return 0;
}

void InitializeCachedValue()
{
    if (!DWORD_AT(0x5d5730)) {
        DWORD_AT(0x5d5730) = 1;
        DWORD_AT(0x5d572c) = DWORD_AT(0xa68fd0);
    }
}

void ResetTableState()
{
    DWORD_AT(0xa6905c) = 0;
    DWORD_AT(0xa69060) = 0;
    DWORD_AT(0xa69064) = 0;
    DWORD_AT(0xa6906c) = 0;
    DWORD_AT(0xa69058) = DWORD_AT(0x59df0c);
}

void SetFunctionTable()
{
    Byte **table = (Byte **)ADDRESS(0x5e2b60);
    table[1] = ADDRESS(0x5618c0);
    table[2] = ADDRESS(0x561940);
    table[3] = ADDRESS(0x561850);
    table[4] = ADDRESS(0x561920);
    table[5] = table[0] = ADDRESS(0x561ce0);
}

// Both searches recheck the final record. The backing table must provide
// a readable sentinel at the end of the counted region.
struct TableEntry { long first, second, third; };

TableEntry *FindSecondKey(long key, TableEntry *table)
{
    TableEntry *entry = table;
    while (entry->second != key && ++entry < table + DWORD_AT(0x5e38b4)) {}
    return entry->second == key ? entry : 0;
}

TableEntry *FindFirstKey(long key, TableEntry *table)
{
    TableEntry *entry = table;
    while (entry->first != key && ++entry < table + DWORD_AT(0x5e38b4)) {}
    return entry->first == key ? entry : 0;
}

long *__fastcall InitStringFields(long *object)
{
    object[3] = object[2] = 0;
    strcpy((char *)object, (char *)ADDRESS(0x59c1d8));
    return object;
}

long *__fastcall InitTagTwo(long *object)
{
    object[0] = (long)ADDRESS(0x593fd0);
    object[2] = 2;
    return object;
}

long *__fastcall InitTagFields(long *object)
{
    object[0] = (long)ADDRESS(0x5940f0);
    object[6] = 0;
    object[41] = 0;
    return object;
}

long *__fastcall InitLinkFields(long *object)
{
    object[0] = (long)ADDRESS(0x594c68);
    object[7] = object[1] = object[6] = object[5] = object[4] = 0;
    return object;
}

long *__fastcall InitTagOne(long *object)
{
    object[0] = (long)ADDRESS(0x593e60);
    object[1] = 1;
    return object;
}
