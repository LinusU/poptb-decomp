#pragma pack(1)
struct Nod18 {
 char pad[8];
 Nod18 *next;
 char pad2[0x1f];
 unsigned char key;
 char pad3[0x4e];
 unsigned char flags;
};
#pragma pack()
int Op18DA0(Nod18 *obj,int x)
{
 int r=0;
 Nod18 *n=*(Nod18 **)((char *)obj+0x881);
 while (n) {
  if ((unsigned short)x==n->key && (n->flags&0x80))
   ++r;
  n=n->next;
 }
 return r;
}
