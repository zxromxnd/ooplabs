#include "cube_shape.h"
#include <algorithm>
void CubeShape::SetGeometry(POINT first, POINT last)
{
    RectShape::SetGeometry(first, last);
}
void CubeShape::Show(HDC dc, bool rubber)
{
    const RECT original = coordinates;
    const long offset = std::min(original.right - original.left,
                                 original.bottom - original.top) /
                        4;
    const RECT front{original.left, original.top + offset,
                     original.right - offset, original.bottom};
    const RECT back{original.left + offset, original.top, original.right,
                    original.bottom - offset};
    coordinates = front;
    RectShape::Show(dc, rubber);
    coordinates = back;
    RectShape::Show(dc, rubber);
    Set(front.left, front.top, back.left, back.top);
    LineShape::Show(dc, rubber);
    Set(front.right, front.top, back.right, back.top);
    LineShape::Show(dc, rubber);
    Set(front.left, front.bottom, back.left, back.bottom);
    LineShape::Show(dc, rubber);
    Set(front.right, front.bottom, back.right, back.bottom);
    LineShape::Show(dc, rubber);
    coordinates = original;
}
