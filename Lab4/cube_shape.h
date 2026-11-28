#pragma once
#include "line_shape.h"
#include "rect_shape.h"
class CubeShape : public LineShape, public RectShape
{
  public:
    Shape *Clone() const override
    {
        return new CubeShape(*this);
    }
    const wchar_t *Name() const override
    {
        return L"Каркас куба";
    }
    const char *Type() const override
    {
        return "cube";
    }
    void SetGeometry(POINT first, POINT last) override;
    void Show(HDC dc, bool rubber = false) override;
};
