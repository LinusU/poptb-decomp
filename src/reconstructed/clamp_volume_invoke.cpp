extern unsigned char image_data[];
void Target8B350(void);
void ClampVolumeAndInvoke(void *object)
{
 int value=*(int *)((char *)object+0x34)>>9;
 if (value<0)
  value=0;
 if (value>0x7f)
  value=0x7f;
 image_data[0x895db5-0x402000]=value;
 Target8B350();
}
