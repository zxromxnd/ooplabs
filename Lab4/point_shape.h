#pragma once
#include "shape.h"
class PointShape : public virtual Shape
{
  public:
    Shape *Clone() const override
    {
        return new PointShape(*this);
    }
    const wchar_t *Name() const override
    {
        return L"Крапка";
    }
    const char *Type() const override
    {
        return "point";
    }
    bool IsPoint() const override
    {
        return true;
    }
    void Show(HDC dc, bool rubber = false) override;
};
