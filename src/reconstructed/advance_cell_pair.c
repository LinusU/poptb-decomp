/*
 * Byte-exact reconstruction of the cell-pair advance at PC RVA 0x00005090.
 *
 * Callers copy one packed coordinate dword into an object field before calling
 * this routine. The reference treats that dword as two unsigned words and
 * normalizes each with `(value & 0xfe00) + 0x100`. The historical name and
 * translation-unit boundary are not established.
 * See research/advance-cell-pair.md.
 */
typedef struct CellPair {
    unsigned short x;
    unsigned short y;
} CellPair;

void AdvanceCellPair(CellPair *cell)
{
    cell->x = (unsigned short)((cell->x & 0xfe00u) + 0x100u);
    cell->y = (unsigned short)((cell->y & 0xfe00u) + 0x100u);
}
