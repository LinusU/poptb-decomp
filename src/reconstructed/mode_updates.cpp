#include "pc_data.h"

void StoreObjectMode(Byte *object)
{
    *(long *)(object + 0x30) = 3;
    if (BYTE_AT(0x89bc61) & 0x20) {
        switch (BYTE_AT(0x89bc60)) {
        case 1: *(long *)(object + 0x30) = 0; break;
        case 4: *(long *)(object + 0x30) = 1; break;
        case 10: *(long *)(object + 0x30) = 2; break;
        }
    }
}

int ClampSpeed()
{
    signed char *speed = (signed char *)ADDRESS(0x89d172);
    *speed = (signed char)((*(long *)ADDRESS(0x5ca850) * 3 / 4) & ~1);
    if (*speed < 8)
        *speed = 8;
    if (*speed > 32)
        *speed = 32;
    return *speed;
}

void SynchronizeModeFlag()
{
    if (WORD_AT(0x89c6c1) == 2) {
        if (BYTE_AT(0x5fe3fc) & 1)
            BYTE_AT(0x89c6e7) = 7;
    } else {
        Byte flags = *(volatile Byte *)ADDRESS(0x5fe3fc);
        if (BYTE_AT(0x89c6e7) == 7)
            BYTE_AT(0x5fe3fc) = flags | 1;
        else
            BYTE_AT(0x5fe3fc) = flags & ~1;
    }
}

void CopyMode(Byte mode)
{
    BYTE_AT(0x59dee0) = 1;
    if (mode == 7) {
        BYTE_AT(0x89d16e) = BYTE_AT(0x89c6dd);
        if (BYTE_AT(0x88f000) == 2)
            BYTE_AT(0x749cf0) = BYTE_AT(0x984590);
    }
    if (mode)
        BYTE_AT(0x88f001) = mode;
    BYTE_AT(0x88f002) = 5;
    BYTE_AT(0x88f003) = 0;
}

void StoreModeValue(unsigned long value)
{
    DWORD_AT(0x6a9b1c) = value;
    if (value == DWORD_AT(0x6a98f0))
        BYTE_AT(0x6a9900) = 16;
    else if (value == DWORD_AT(0x6a98f4))
        BYTE_AT(0x6a9900) = 24;
    else if (value == DWORD_AT(0x6a98fc))
        BYTE_AT(0x6a9900) = 12;
}

int RequestUpdate(int, int enabled)
{
    if (enabled)
        DWORD_AT(0x5ca864) = 1;
    return 1;
}

int RequestAlternateUpdate(int, int enabled)
{
    if (enabled)
        DWORD_AT(0x5cd938) = 1;
    return 1;
}

void ClearSpeedMask(Byte mask)
{
    BYTE_AT(0x96ead4) &= ~mask;
    if (!BYTE_AT(0x96ead4))
        DWORD_AT(0x5ca850) = DWORD_AT(0x5ca848);
}

void CopyActiveMode(Byte *object)
{
    if (*(long *)(object + 0x10))
        BYTE_AT(0x5cae74) = object[0x63];
}

int TestModePair()
{
    if ((BYTE_AT(0x96a860) & 1) && !DWORD_AT(0x96a85c))
        return 1;
    return 0;
}

long SelectModeGlobal(signed char mode)
{
    switch (mode) {
    case 1: return DWORD_AT(0x973000);
    case 2: return DWORD_AT(0x973004);
    case 3: return DWORD_AT(0x9730b4);
    default: return DWORD_AT(0x972f34);
    }
}

void SetScaleMode(int scale)
{
    if (scale && scale != 256) {
        DWORD_AT(0x89c669) |= 0x100000;
        DWORD_AT(0x89c6a9) = scale;
    } else {
        DWORD_AT(0x89c669) &= ~0x100000;
    }
}

void ClampModeByte(Byte *object)
{
    int value = *(long *)(object + 0x34) >> 9;
    if (value < 0)
        value = 0;
    if (value > 127)
        value = 127;
    BYTE_AT(0x895db4) = (Byte)value;
}

void ReadModeSwitch(long *object)
{
    if (BYTE_AT(0x895db1))
        object[10] = 1;
    else
        object[10] = 0;
}

void WriteModeSwitch(long *object)
{
    if (object[10])
        DWORD_AT(0x895da4) |= 0x8000;
    else
        DWORD_AT(0x895da4) &= ~0x8000;
}

void ReadInverseSwitch(long *object)
{
    if (BYTE_AT(0x895da6) & 1)
        object[10] = 0;
    else
        object[10] = 1;
}

void StoreModeUnlessLocked(long *object)
{
    if (DWORD_AT(0x5d54d0) != 1)
        DWORD_AT(0x5d54d0) = object[10] ? 2 : 0;
}

int TestIdleMode()
{
    if ((BYTE_AT(0x87cabc) & 1) && !BYTE_AT(0x89c6e7))
        return 1;
    return 0;
}

int TestAlternateMode()
{
    if ((BYTE_AT(0x89d17c) & 0x20) && (BYTE_AT(0x87cac0) & 1) &&
        (!BYTE_AT(0x89c6e7) || BYTE_AT(0x89c6e7) == 13))
        return 1;
    return 0;
}

void ReadHighModeBit(long *object)
{
    if (BYTE_AT(0x895da5) & 0x80)
        object[10] = 1;
    else
        object[10] = 0;
}

void ReadAlternateHighBit(long *object)
{
    if (BYTE_AT(0x895da7) & 0x80)
        object[10] = 1;
    else
        object[10] = 0;
}

void ResetModeFields(unsigned short value)
{
    WORD_AT(0x89c6e3) = value;
    if (value) {
        WORD_AT(0x969e8c) = 0;
        BYTE_AT(0x969e96) = 0;
        WORD_AT(0x969e8e) = 0;
        BYTE_AT(0x969e99) = 0;
        BYTE_AT(0x969e98) = 0;
    }
}

void UpdateSelectedWord(Byte *object)
{
    unsigned long value = *(unsigned short *)(object + 0x24);
    if (WORD_AT(0x969e8a) != value) {
        BYTE_AT(0x969e97) &= ~2;
        WORD_AT(0x969e8a) = (unsigned short)value;
        BYTE_AT(0x969e94) = 0;
    }
}

void CommitMode()
{
    if (BYTE_AT(0x88f001))
        BYTE_AT(0x88f000) = BYTE_AT(0x88f001);
    BYTE_AT(0x88f002) = 1;
    BYTE_AT(0x88f003) = 0;
}

void CopyFlaggedWord(Byte *object, int index)
{
    unsigned short value = ((unsigned short *)ADDRESS(0x89b7a5))[index];
    *(unsigned long *)(object + 0x596) |= 0x40;
    *(unsigned short *)(object + 0x5a6) = value;
}
