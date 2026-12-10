extern void __cdecl Lock167(int slot);
extern void __cdecl Unlock167(int slot);
extern void *__cdecl T167a0(void *object);
void *LockedOperation167(void *object, void *data)
{
 void *result;
 Lock167(11);
 result=T167a0(object);
 Unlock167(11);
 return result;
}
