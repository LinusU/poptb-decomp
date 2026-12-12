#include "pc_data.h"
#include <string.h>

// The clear spans are independent observations, not inferred struct sizes.
void T29FF0x()
{
    memset(ADDRESS(0x88f000), 0, 0x385c * 4 + 3);
    memset(ADDRESS(0x89d178), 0, 0x34659 * 4);
    memset(ADDRESS(0x74a340), 0, 0x4c9f8 * 4 + 3);
    memset(ADDRESS(0x984560), 0, 0x8c * 4 + 2);
    memset(ADDRESS(0x87cbd0), 0, 0x0c * 4);

    WORD_AT(0x89c6cf) = 640;
    DWORD_AT(0x89d178) = 0x023cece7;
    DWORD_AT(0x89bc72) = 0x023cece7;
    WORD_AT(0x89c6d1) = 480;
    WORD_AT(0x89c6d3) = 8;
}
