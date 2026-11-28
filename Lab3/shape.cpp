#include "shape.h"

void Shape::Set(long x1, long y1, long x2, long y2)
{
    xs1 = x1;
    ys1 = y1;
    xs2 = x2;
    ys2 = y2;
}

RECT Shape::Bounds() const
{
    return {xs1, ys1, xs2, ys2};
}

void PointShape::Show(HDC dc) const
{
    SetPixelV(dc, xs1, ys1, RGB(0, 0, 0));
}

void PointShape::ShowRubber(HDC dc) const
{
    Show(dc);
}

void LineShape::Show(HDC dc) const
{
    MoveToEx(dc, xs1, ys1, nullptr);
    LineTo(dc, xs2, ys2);
}

void LineShape::ShowRubber(HDC dc) const
{
    Show(dc);
}

void RectShape::Show(HDC dc) const
{
    ShowRubber(dc);
}

void RectShape::ShowRubber(HDC dc) const
{
    HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
    Rectangle(dc, xs1, ys1, xs2, ys2);
    SelectObject(dc, oldBrush);
}

void EllipseShape::Show(HDC dc) const
{
    HBRUSH brush = CreateSolidBrush(RGB(255, 192, 203));
    HGDIOBJ oldBrush = SelectObject(dc, brush);
    Ellipse(dc, xs1, ys1, xs2, ys2);
    SelectObject(dc, oldBrush);
    DeleteObject(brush);
}

void EllipseShape::ShowRubber(HDC dc) const
{
    HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
    Ellipse(dc, xs1, ys1, xs2, ys2);
    SelectObject(dc, oldBrush);
}
