struct NestedOwner {
 unsigned char pad[0x58];
 void **link;
};

int __fastcall ResetNestedPair(NestedOwner *object)
{
 if (object->link) {
   void *node=*object->link;
   if (node) {
     *(int *)((char *)node+4)=0;
     *object->link=0;
   }
 }
 return 0;
}
