void Target998C0(void);
void Target998E0(void);
void SelectByField28(void *object)
{
 if (*(int *)((char *)object+0x28))
  Target998C0();
 else
  Target998E0();
}
