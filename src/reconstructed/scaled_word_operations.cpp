extern unsigned char image_data[];

extern void T99930();
void ZeroSixFlags999()
{
 image_data[0x984681-0x402000]=0;
 image_data[0x984781-0x402000]=0;
 image_data[0x984683-0x402000]=0;
 image_data[0x984783-0x402000]=0;
 image_data[0x984682-0x402000]=0;
 image_data[0x984782-0x402000]=0;
 T99930();
}

extern int T1616(void *first, void *second);
void RefcountOp161(void *first, void *second, int *count)
{
 int r=T1616(first,second);
 if ((short)r==-1)
   *count=-1;
 else
   ++*count;
}

struct ObjE25 {
 void PushScaledWords(int w0, int w2, int z1, int z2, int flag);
};
void ForwardScaledWords(void *object)
{
 (*(ObjE25 *)&image_data[0x5fe2f0-0x402000]).PushScaledWords(*(short *)object,*(short *)((char *)object+2),0,0,0x800);
}

struct ObjFc9 {
 void ReportOnce(int mode, char *name);
};
void InitOnceFc9()
{
 if (*(int *)&image_data[0x5d5720-0x402000]!=0) {
   (*(ObjFc9 *)&image_data[0xd05e58-0x402000]).ReportOnce(5,(char *)&image_data[0x4fd590-0x402000]);
   *(int *)&image_data[0x5d5720-0x402000]=0;
 }
}
