#include <string.h>
struct ImageInput {unsigned char gap[0x18];unsigned short height;unsigned char depth;unsigned char compressed:1;};
struct ImageOutput {unsigned short planeCount;unsigned short compression;unsigned long height;unsigned long imageSize;unsigned short stride;unsigned short depth;};

struct ExtendedImageOutput {
    unsigned short planeCount;
    unsigned short compression;
    unsigned long height;
    unsigned long imageSize;
    unsigned short stride;
    unsigned short depth;
    unsigned short extra;
};

void __fastcall BuildImageInfo(void *object,int unused,ImageInput *input,ImageOutput *output)
{
  unsigned short depth=input->depth;
  unsigned long height=input->height;
  unsigned short compression=(unsigned short)(input->compressed?2:1);
  memset(output,0,16);
  output->planeCount=1;
  output->height=height;
  output->compression=compression;
  long stride=(long)compression*depth; stride=stride/8;
  output->stride=(short)stride;
  output->imageSize=(unsigned short)stride*height;
  output->depth=depth;
}

void __fastcall BuildExtendedImageInfo(void *object,int unused,ImageInput *input,ExtendedImageOutput *output)
{
    unsigned short compression=(unsigned short)(input->compressed?2:1);

    memset(output,0,16);
    output->planeCount=1;
    output->compression=compression;
    output->height=input->height;
    {
        long stride=(long)input->depth*compression;
        stride=stride/8;
        output->stride=(short)stride;
        output->imageSize=(unsigned short)stride*input->height;
        output->depth=input->depth;
    }
    output->extra=0;
}
