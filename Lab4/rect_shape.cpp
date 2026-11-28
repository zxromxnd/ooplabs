#include "rect_shape.h"
#include <algorithm>
void RectShape::SetGeometry(POINT first, POINT last)
{
    Set(std::min(first.x, last.x), std::min(first.y, last.y),
        std::max(first.x, last.x), std::max(first.y, last.y));
}
void RectShape::Show(HDC dc, bool)
{
    auto old = SelectObject(dc, GetStockObject(NULL_BRUSH));
    Rectangle(dc, coordinates.left, coordinates.top, coordinates.right,
              coordinates.bottom);
    SelectObject(dc, old);
}
