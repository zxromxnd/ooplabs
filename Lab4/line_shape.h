#pragma once
#include "shape.h"
class LineShape : public virtual Shape
{
  public:
    Shape *Clone() const override
    {
        return new LineShape(*this);
    }
    const wchar_t *Name() const override
    {
        return L"Лінія";
    }
    const char *Type() const override
    {
        return "line";
    }
    void Show(HDC dc, bool rubber = false) override;
};
