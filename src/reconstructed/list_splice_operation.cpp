#pragma pack(1)
struct S5 {
 int dw;
 char b;
};
#pragma pack()
void Op158b80(int a,int b,int c)
{
 if (a && b) {
  *(S5 *)(b+0x44)=*(S5 *)c;
  *(int *)(b+8)|=2;
 }
}
