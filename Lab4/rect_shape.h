#pragma once
#include "shape.h"
class RectShape : public virtual Shape
{
  public:
    Shape *Clone() const override
    {
        return new RectShape(*this);
    }
    const wchar_t *Name() const override
    {
        return L"Прямокутник";
    }
    const char *Type() const override
    {
        return "rect";
    }
    void SetGeometry(POINT first, POINT last) override;
    void Show(HDC dc, bool rubber = false) override;
};
