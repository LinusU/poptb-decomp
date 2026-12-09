long TranslateModeFlags(unsigned long flags)
{
 if((flags&0x20)!=0)return 5;
 if((flags&0x08)!=0)return 1;
 if((flags&0x04)!=0)return 2;
 if((flags&0x01)!=0)return 3;
 return (flags&2)*2;
}
