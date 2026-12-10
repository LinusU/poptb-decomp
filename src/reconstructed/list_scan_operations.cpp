extern unsigned char image_data[];

extern void T2b910();
void FillAndStore2b9()
{
 int *p=(int *)&image_data[0x8979d3-0x402000];
 for (int i=0x5e2;i!=0;i--)
   *p++=0;
 *(int *)&image_data[0x89d184-0x402000]=0;
 T2b910();
}

extern void T126db0a();
struct Obj126d { void Op126d(); void Op126e(); };
void Chain126d()
{
 T126db0a();
 ((Obj126d *)&image_data[0xd0595c-0x402000])->Op126d();
 ((Obj126d *)&image_data[0xd05940-0x402000])->Op126e();
}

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
