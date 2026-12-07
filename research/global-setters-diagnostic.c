typedef unsigned char BYTE;
typedef long LONG;

extern BYTE settingb_96aa9c[4];
extern LONG value_58f150;
extern LONG setting_65adc0;

void SetA000428110(long v)
{
    *(LONG *)(settingb_96aa9c + 2) = v;
}

void CopyB000429090(void)
{
    setting_65adc0 = value_58f150;
}

void SetB0004290a0(long v)
{
    setting_65adc0 = v;
}
