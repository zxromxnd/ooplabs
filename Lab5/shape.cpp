#include "shape.h"
void Shape::Set(long x1, long y1, long x2, long y2)
{
    coordinates = {x1, y1, x2, y2};
}
RECT Shape::Bounds() const
{
    return coordinates;
}
void Shape::SetGeometry(POINT first, POINT last)
{
    Set(first.x, first.y, last.x, last.y);
}
