#include "line_shape.h"
void LineShape::Show(HDC dc, bool)
{
    MoveToEx(dc, coordinates.left, coordinates.top, nullptr);
    LineTo(dc, coordinates.right, coordinates.bottom);
}
