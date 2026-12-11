extern unsigned char image_data[];
extern char T9e7(int);
void Op9e7d0(int a)
{
 if (*(int *)(a+0x10) && *(int *)(a+0x4f) && *(char *)(a+0x5a)!=4)
  *(char *)&image_data[0x5cae78-0x402000]=T9e7(*(int *)(a+0x63));
}
extern void TEB1(void *,void *,int);
extern int TEB2();
extern void TEB3(void *);
void OpEb70(int x)
{
 if (x)
  return;
 void *o=*(void **)&image_data[0x5d8c9c-0x402000];
 if (*(short *)o)
  return;
 TEB1(o,(void *)&image_data[0x59994c-0x402000],0x1d97);
 if (TEB2())
  TEB3(*(void **)&image_data[0x5d8c9c-0x402000]);
}
