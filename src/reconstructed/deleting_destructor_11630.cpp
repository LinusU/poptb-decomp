extern unsigned char image_data[];
extern void BaseDtorD5();
extern void DeleteTargetD5(void *);
struct DeletableD5 {
 void *DeleteSelf(int flags);
};
void *DeletableD5::DeleteSelf(int flags)
{
 *(void ***)this=(void **)(image_data+(0x58f0c0-0x402000));
 BaseDtorD5();
 if (flags&1)
  DeleteTargetD5(this);
 return this;
}
