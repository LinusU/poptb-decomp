#include "asset_io.h"

// PC RVA 0x0009a5f0. The path at VA 0x005ca880 is data/MWSEARCH.DAT.
void LoadWoodSearch()
{
    int result;
    PrepareReadA();
    PrepareReadB();
    SetReadPath(DATA_AT(0x89cd23), DATA_AT(0x5ca880));
    ReadAsset(DATA_AT(0x89cd23), DATA_AT(0x8929cd), 0x2080, &result);
}
