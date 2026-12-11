extern unsigned char image_data[];
#define G32(a) (*(int *)&image_data[(a)-0x402000])
struct Node1ba0 {
 struct Node1ba0 *f0;
 struct Node1ba0 *f4;
};
void MoveNode1ba0(Node1ba0 *node)
{
 if (node->f0!=0)
   node->f0->f4=node->f4;
 else
   G32(0x890324)=(int)node->f4;
 if (node->f4!=0)
   node->f4->f0=node->f0;
 node->f0=0;
 node->f4=(Node1ba0 *)G32(0x890328);
 G32(0x890328)=(int)node;
 if (node->f4!=0)
   node->f4->f0=node;
}

int Scale4a210(int p1)
{
 short w=*(short *)&image_data[0x89c6d1-0x402000];
 return (w*p1+w/2)/65536;
}

extern void T116890a(int a, int b, int c);
extern void T116890b(int a, int b, int c);
void Dispatch116890(int p1, int p2, int p3)
{
 if (image_data[0x5da074-0x402000]&4)
   T116890a(p1,p2,p3);
 else
   T116890b(p1,p2,p3);
}
