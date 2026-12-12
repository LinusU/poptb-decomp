#include "pc_data.h"

// 0x194b0, 0x1b4c0 and 0x1b5e0 use the player stride from 0x3e890.
#define PLAYER(i) (ADDRESS(0x89d1c8) + (i) * 0xc65)

Byte HasPlayerValue(int index)
{
    Byte *player = PLAYER(index);
    if (player[0xc20]) {
        long value = *(long *)(player + 0x949);
        if (value && value < 96)
            return 1;
    }
    return 0;
}

Byte BelowPlayerLimit(signed char index)
{
    Byte *player = PLAYER(index);
    return *(long *)(player + 0x925) + *(long *)(player + 0x929) < 80;
}

int CountPlayersWithoutValue()
{
    int count = 0;
    Byte *player = PLAYER(0);
    for (int left = 4; left; player += 0xc65, --left)
        if (player[0xc20] && !*(long *)(player + 0x949))
            ++count;
    return count;
}

void AddPlayerCounter(signed char index, int slot, unsigned long amount)
{
    if (index != -1)
        ((unsigned long *)ADDRESS(0x969dc6))[index * 12 + slot] += amount;
}

long ReadPlayerTable(Byte *player, int column)
{
    int index = (signed char)player[0xc22];
    return ((long *)ADDRESS(0x9607b2))[index * 3138 + column];
}
