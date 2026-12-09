typedef signed char SBYTE;typedef unsigned char BYTE;
#pragma pack(push,1)
typedef struct ScaledModeStorage {
 BYTE gap_input[0x1c8850];
 long input;
 BYTE gap_flags[0x2d1e17];
 BYTE flags;
 BYTE gap_divisor[0x3d];
 long divisor;
 BYTE gap_value[0xac5];
 SBYTE value;
} ScaledModeStorage;
#pragma pack(pop)
extern ScaledModeStorage scaled_mode_storage;
long CalculateScaledModeByte(void)
{
 SBYTE value=(SBYTE)((scaled_mode_storage.input*3/4)&-2);
 scaled_mode_storage.value=value;
 if(value<8)scaled_mode_storage.value=8;
 if(scaled_mode_storage.value>0x20)scaled_mode_storage.value=0x20;
 if((scaled_mode_storage.flags&0x10)!=0)scaled_mode_storage.value=(SBYTE)(((long)scaled_mode_storage.value<<8)/scaled_mode_storage.divisor);
 return scaled_mode_storage.value;
}
