#pragma pack(push, 1)
typedef struct ObjectRectangle { unsigned long first; unsigned long second; unsigned long third; unsigned long fourth; } ObjectRectangle;
class RectangleObject {
public:
    void CopyRectangle(ObjectRectangle *rectangle);
private:
    unsigned char observed_prefix[0x10];
    ObjectRectangle rectangle_10;
    unsigned char observed_gap[0x0c];
    unsigned long flags_2c;
};
#pragma pack(pop)
void RectangleObject::CopyRectangle(ObjectRectangle *rectangle)
{
    ObjectRectangle *destination = &rectangle_10;
    unsigned long fourth;

    destination->first = rectangle->first;
    destination->second = rectangle->second;
    destination->third = rectangle->third;
    fourth = rectangle->fourth;
    flags_2c |= 0x1000;
    destination->fourth = fourth;
}
