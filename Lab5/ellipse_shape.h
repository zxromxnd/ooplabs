#pragma once
#include "shape.h"
class EllipseShape : public virtual Shape
{
  public:
    Shape *Clone() const override
    {
        return new EllipseShape(*this);
    }
    const wchar_t *Name() const override
    {
        return L"Еліпс";
    }
    const char *Type() const override
    {
        return "ellipse";
    }
    void SetGeometry(POINT first, POINT last) override;
    void Show(HDC dc, bool rubber = false) override;
};
