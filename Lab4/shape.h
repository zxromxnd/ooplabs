#pragma once
#include "framework.h"

class Shape
{
  protected:
    RECT coordinates{};

  public:
    virtual ~Shape() = default;
    void Set(long x1, long y1, long x2, long y2);
    RECT Bounds() const;
    virtual void SetGeometry(POINT first, POINT last);
    virtual Shape *Clone() const = 0;
    virtual const wchar_t *Name() const = 0;
    virtual const char *Type() const = 0;
    virtual bool IsPoint() const
    {
        return false;
    }
    virtual void Show(HDC dc, bool rubber = false) = 0;
};
