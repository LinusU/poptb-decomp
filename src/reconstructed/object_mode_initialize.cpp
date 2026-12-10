struct ModeObject;
void InitializeModeObject(ModeObject *object);
void ConfigureModeObject(ModeObject *object,unsigned short mode)
{
 InitializeModeObject(object);
 unsigned long flags=*(unsigned long *)((char *)object+0xc)|0x80;
 *(unsigned short *)((char *)object+0x57)=mode;
 *(unsigned long *)((char *)object+0xc)=flags;
 flags|=0x1000;
 *(unsigned long *)((char *)object+0xc)=flags;
}
