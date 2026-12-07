typedef long LONG;
extern LONG dirty_flags_64f470;
extern long *predptr;
void dpred1(void){ *predptr |= 2; }
void dpred2(void){ long *p = &dirty_flags_64f470; *p |= 2; }

void TerrainInvalidate(void)
{
    dirty_flags_64f470 |= 2;
}
