#pragma pack(push,1)
struct RectangleObject {
    long x1;
    long y1;
    long x2;
    long y2;
    void SortCorners();
};
#pragma pack(pop)

void SortRectangleCoordinates(long *rectangle)
{
    if(rectangle[2]<rectangle[0]) {
        rectangle[0]^=rectangle[2];
        rectangle[2]^=rectangle[0];
        rectangle[0]^=rectangle[2];
    }
    if(rectangle[1]>rectangle[3]) {
        rectangle[1]^=rectangle[3];
        rectangle[3]^=rectangle[1];
        rectangle[1]^=rectangle[3];
    }
}

void RectangleObject::SortCorners()
{
    if(x2<x1) {
        x1^=x2;
        x2^=x1;
        x1^=x2;
    }
    if(y1>y2) {
        y1^=y2;
        y2^=y1;
        y1^=y2;
    }
}
