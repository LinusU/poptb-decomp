/*
 * Near-miss probe for PC RVA 0x00050450. The ring-distance semantics match, but
 * the isolated MSVC 4.2 allocation differs from the reference in pointer load
 * order, absolute-value temporaries, square order and LEA operand order.
 * Not claimed as an implementation match. See research/function-survey-2026-12-07.md.
 */
typedef struct Point {
    short x;
    short y;
} Point;

long RingDistanceSquared(const Point *a, const Point *b)
{
    long dx = b->x - a->x;
    long dy = b->y - a->y;
    long abs_dx = dx;
    long abs_dy;

    if (dx < 0)
        abs_dx = -abs_dx;
    abs_dy = dy;
    if (dy < 0)
        abs_dy = -abs_dy;
    if (abs_dx > 0x8000)
        dx = 0x10000 - abs_dx;
    if (abs_dy > 0x8000)
        dy = 0x10000 - abs_dy;
    return dx * dx + dy * dy;
}
