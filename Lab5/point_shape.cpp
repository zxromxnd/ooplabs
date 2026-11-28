#include "point_shape.h"
void PointShape::Show(HDC dc, bool)
{
    SetPixelV(dc, coordinates.left, coordinates.top, RGB(0, 0, 0));
}
