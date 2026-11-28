#include "line_oo_shape.h"
void LineOOShape::SetGeometry(POINT first, POINT last)
{
    Shape::SetGeometry(first, last);
}
void LineOOShape::Show(HDC dc, bool rubber)
{
    const RECT original = coordinates;
    LineShape::Show(dc, rubber);
    constexpr long radius = 7;
    Set(original.left - radius, original.top - radius,
        original.left + radius, original.top + radius);
    EllipseShape::Show(dc, rubber);
    Set(original.right - radius, original.bottom - radius,
        original.right + radius, original.bottom + radius);
    EllipseShape::Show(dc, rubber);
    coordinates = original;
}
