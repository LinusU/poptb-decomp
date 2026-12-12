// Shared PC call sites in the level and wood-search loaders. Provisional ABI.
extern unsigned char image_data[];
#define DATA_AT(va) (image_data + ((va) - 0x402000))

extern void PrepareReadA();
extern void PrepareReadB();
extern void SetReadPath(unsigned char *buffer, const unsigned char *path);
extern int ReadAsset(unsigned char *path, unsigned char *destination,
                     int limit, int *out);
