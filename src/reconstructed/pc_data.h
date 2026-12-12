// Provisional address model for 32-bit MSVC. These VAs identify data
// operands, without assuming that nearby globals formed one structure.
typedef unsigned char Byte;
extern Byte image_data[];
#define ADDRESS(va) (image_data + ((va) - 0x402000))
#define BYTE_AT(va) (*ADDRESS(va))
#define WORD_AT(va) (*(unsigned short *)ADDRESS(va))
#define DWORD_AT(va) (*(unsigned long *)ADDRESS(va))
