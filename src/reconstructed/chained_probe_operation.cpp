extern unsigned char image_data[];
extern int T16a760x(int,int,int);
void Op16A790(int p1,int p2)
{
 if (T16a760x(*(int *)p1,*(int *)p2,p1) && T16a760x(*(int *)(p1+4),1,p1+4))
  ++*(int *)(p1+8);
 if (T16a760x(*(int *)(p1+4),*(int *)(p2+4),p1+4))
  ++*(int *)(p1+8);
 int c=*(int *)(p1+8);
 p1+=8;
 T16a760x(c,*(int *)(p2+8),p1);
}
