extern void ReleaseStartupBuffer(void *);
extern void StopSystemA(), StopSystemB(), StopSystemC(), StopSystemD(), StopSystemE();
extern unsigned char systemsRunning;
int StopSystemsOnce()
{
    if (systemsRunning) {
        systemsRunning = 0;
        StopSystemA();
        StopSystemB();
        StopSystemC();
        StopSystemD();
        StopSystemE();
        return 1;
    }
    return 0;
}

struct StartupObject { ~StartupObject(); };
extern StartupObject *startupObject;
void DeleteStartupObject()
{
    delete startupObject;
    startupObject = 0;
}

extern "C" void free(void *);
extern void *volatile firstAllocation, *volatile secondAllocation;
extern int allocationFlags;
void FreeStartupPair()
{
    if (firstAllocation) {
        free(firstAllocation);
        firstAllocation = 0;
    }
    if (secondAllocation) {
        free(secondAllocation);
        secondAllocation = 0;
    }
    __asm or dword ptr [allocationFlags], 2
}

struct ResourceObject { virtual ~ResourceObject(); };
struct ResourceSlot {
    char prefix[32];
    ResourceObject *object;
    char reserved[8];
    int flag;
};
extern ResourceSlot resources[];
extern int resourceCount;
extern void UnregisterResource(void *);
void ReleaseResources()
{
    ResourceSlot *slot = resources;
    for (int i = 0; i < resourceCount; ++i, ++slot) {
        if (!slot->flag) UnregisterResource(slot->object);
        delete slot->object;
        slot->flag = 0;
    }
}

extern void *volatile bufferA, *volatile bufferB, *volatile bufferC, *volatile bufferD;
void ReleaseStartupBuffers()
{
    if (bufferA) ReleaseStartupBuffer(bufferA);
    if (bufferB) ReleaseStartupBuffer(bufferB);
    if (bufferC) ReleaseStartupBuffer(bufferC);
    if (bufferD) ReleaseStartupBuffer(bufferD);
    bufferA = 0; bufferB = 0; bufferC = 0; bufferD = 0;
}

extern void ReleaseResourceMemory(void *);
extern void FinishResourceCleanup();
extern char resourceA[], resourceB[], resourceC[], resourceD[], resourceE[], resourceF[], resourceG[];
extern void *resourceMemory, *resourceDataA, *resourceDataB, *resourceDataC;
void ClearResourceState()
{
    UnregisterResource(resourceA);
    UnregisterResource(resourceB);
    UnregisterResource(resourceC);
    UnregisterResource(resourceD);
    UnregisterResource(resourceE);
    ReleaseResourceMemory(resourceMemory);
    ReleaseStartupBuffer(resourceDataA);
    ReleaseStartupBuffer(resourceDataB);
    ReleaseStartupBuffer(resourceDataC);
    UnregisterResource(resourceF);
    UnregisterResource(resourceG);
    FinishResourceCleanup();
    ReleaseResources();
}

struct Record52 { int pad[2]; void *payload; char tail[40]; };
struct Record24 { int pad[2]; void *payload; int reserved[2]; void *extra; };
extern Record52 *records52;
extern Record24 *records24;
extern int count52, count24;
extern char recordOwner[];
extern void PrepareRecordCleanup(), FinishRecordCleanup();
void ReleaseRecordArrays()
{
    PrepareRecordCleanup();
    Record52 *a = records52;
    int i;
    for (i = 0; i < count52; ++i, ++a)
        ReleaseStartupBuffer(a->payload);
    ReleaseStartupBuffer(records52);
    Record24 *b = records24;
    for (int j = 0; j < count24; ++j, ++b) {
        ReleaseStartupBuffer(b->payload);
        ReleaseStartupBuffer(b->extra);
    }
    ReleaseStartupBuffer(records24);
    UnregisterResource(recordOwner);
    FinishRecordCleanup();
}
