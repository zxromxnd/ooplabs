#include "ellipse_shape.h"
#include <cstdlib>
void EllipseShape::SetGeometry(POINT first, POINT last)
{
    long dx = std::abs(last.x - first.x), dy = std::abs(last.y - first.y);
    Set(first.x - dx, first.y - dy, first.x + dx, first.y + dy);
}
void EllipseShape::Show(HDC dc, bool rubber)
{
    HBRUSH fill = rubber ? nullptr : CreateSolidBrush(RGB(255, 192, 203));
    auto old = SelectObject(dc, fill ? fill : GetStockObject(NULL_BRUSH));
    Ellipse(dc, coordinates.left, coordinates.top, coordinates.right,
            coordinates.bottom);
    SelectObject(dc, old);
    if (fill)
        DeleteObject(fill);
}
