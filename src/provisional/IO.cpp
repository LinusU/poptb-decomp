// Provisional grouping from the PS1 diagnostic in the single-packet handler.
// PC RVA 0x0003e890. Only the two tested bytes and strides are established.
struct TurnPacket {
    unsigned char prefix[12];
    unsigned char opcode;
    unsigned char tail[2];
};

struct PlayerRecord {
    unsigned char prefix[0xc20];
    unsigned char active;
    unsigned char tail[0x44];
};

extern unsigned char image_data[];
extern void DispatchSinglePacket(PlayerRecord *, TurnPacket *);

void DispatchTurnPackets()
{
    if (image_data[0x98f746 - 0x402000] & 0x10)
        return;

    TurnPacket *packet = (TurnPacket *)&image_data[0x89d18c - 0x402000];
    PlayerRecord *player = (PlayerRecord *)&image_data[0x89d1c8 - 0x402000];
    for (int remaining = 4; remaining; ++packet, ++player, --remaining) {
        if (player->active && packet->opcode)
            DispatchSinglePacket(player, packet);
    }
}
