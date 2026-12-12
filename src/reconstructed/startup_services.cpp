struct StartupService {
    virtual void Stop();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Notify(void *, int, int);
    void Detach(void *);
};
extern StartupService *startupService;
extern int serviceEnabled;
extern void *serviceTarget;

void NotifyBeforePump()
{
    if (serviceEnabled == 1 && startupService && serviceTarget)
        startupService->Notify(serviceTarget, 2, 6);
}

void NotifyAfterPump()
{
    if (serviceEnabled == 1 && startupService && serviceTarget)
        startupService->Notify(serviceTarget, 3, 6);
}

struct ServiceNode { ServiceNode *next; };
struct Attachment { void *object; int value; };
struct ServiceOwner {
    void Disconnect();
    ~ServiceOwner();
};
extern ServiceOwner *serviceOwner;
extern ServiceNode *serviceNodes;
extern Attachment serviceAttachments[4];
extern unsigned char serviceActive, serviceFlagA, serviceFlagB;
extern void DestroyServiceNode(ServiceNode *);
void StopStartupService()
{
    serviceActive = 0;
    if (serviceOwner) {
        serviceOwner->Disconnect();
        delete serviceOwner;
    }
    if (startupService) {
        startupService->Notify(0, 1, 1);
        for (unsigned char i = 0; i < 4; ++i)
            if (serviceAttachments[i].object)
                startupService->Detach(&serviceAttachments[i]);
        startupService->Stop();
    }
    startupService = 0;
    serviceOwner = 0;
    ServiceNode *node = serviceNodes;
    while (node) {
        ServiceNode *next = node->next;
        DestroyServiceNode(node);
        node = next;
    }
    serviceFlagA = serviceFlagB = 0;
}
