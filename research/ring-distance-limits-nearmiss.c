/*
 * Near-miss probe for PC RVA 0x000e7a10. The semantics and 99-byte extent match,
 * but MSVC canonicalizes the two limit comparisons to cmp ebx,eax/jle instead
 * of the reference's cmp eax,ebx/jge. Not claimed as an implementation match.
 * See research/function-survey-2026-12-07.md.
 */
typedef struct Point {
    short x;
    short y;
} Point;

unsigned char WithinRingDistance(const Point *a, long radius_a, const Point *b, long radius_b)
{
    long dx = a->x - b->x;
    long dy;
    long limit;

    dx = dx < 0 ? -dx : dx;
    if (dx > 0x7fff)
        dx = 0xffff - dx;
    limit = radius_a + radius_b;
    if (dx >= limit)
        goto done;

    dy = a->y - b->y;
    dy = dy < 0 ? -dy : dy;
    if (dy > 0x7fff)
        dy = 0xffff - dy;
    if (dy >= limit)
        goto done;
    return 1;

done:
    return 0;
}
