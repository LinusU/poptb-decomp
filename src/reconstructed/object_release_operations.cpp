extern void TFree(void *p);
struct Obj296 {
 void *field0;
 void *field4;
 void Release296();
};
void Obj296::Release296()
{
 TFree(field4);
 field4=0;
 TFree(field0);
 field0=0;
}

extern void TMove(void *a, void *b, void *c);
struct Obj25180 {
 void **data;
 int count;
 int field8;
 int capacity;
 void Store25180(void *value);
};
void Obj25180::Store25180(void *value)
{
 if (capacity-count==1)
   TMove(data,(char *)data+4,(void *)(capacity*4-4));
 data[count]=value;
}

#pragma pack(1)
struct Sub25240 {
 char pad[0xa];
 Sub25240 *next;
};
#pragma pack(1)
struct Node25240 {
 char pad[2];
 Sub25240 *sub;
 Node25240 *next;
};
#pragma pack(1)
struct Obj25240 {
 char pad[0x18];
 Node25240 *head;
 void Release25240();
};
void Obj25240::Release25240()
{
 while (head!=0) {
   Node25240 *node=head;
   head=node->next;
   while (node->sub!=0) {
     Sub25240 *s=node->sub;
     node->sub=s->next;
     TFree(s);
   }
   TFree(node);
 }
}
