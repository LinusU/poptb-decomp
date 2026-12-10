extern unsigned char image_data[];
void InvokeQueuedOperation(unsigned long value);
void InvokeQueuedOperationZeroingFlag(void)
{
 *(unsigned long *)(image_data+(0x749cdc-0x402000))=0;
 InvokeQueuedOperation(*(unsigned long *)(image_data+(0x749cd8-0x402000)));
}
