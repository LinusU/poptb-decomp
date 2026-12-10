#pragma pack(1)
struct Node18da {
 char pad[0x8];
 void *next;
 char pad2[0x2b-0xc];
 unsigned char byte2b;
 char pad3[0x7a-0x2c];
 unsigned char byte7a;
};
struct Obj18da {
 char pad[0x881];
 void *head;
};
#pragma pack()
int CountMatches18da(Obj18da *obj, unsigned int key)
{
 int count=0;
 Node18da *n=(Node18da *)obj->head;
 while (n!=0) {
   if (n->byte2b==(key&0xffff) && (n->byte7a&0x80)!=0)
     count++;
   n=(Node18da *)n->next;
 }
 return count;
}
