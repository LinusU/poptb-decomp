#pragma pack(push, 1)
struct WidthScalingObject {
    unsigned char observed_prefix[0x10];
    unsigned char widths[40];
    long ScaleByWidth(long scale,long index);
};
#pragma pack(pop)

long WidthScalingObject::ScaleByWidth(long scale,long index)
{
    long width=widths[index*4];
    return (((1<<width)-1)*scale+0x7f)/0xff;
}
