#pragma once
#include "ellipse_shape.h"
#include "line_shape.h"
class LineOOShape : public LineShape, public EllipseShape
{
  public:
    Shape *Clone() const override
    {
        return new LineOOShape(*this);
    }
    const wchar_t *Name() const override
    {
        return L"Лінія з кружечками";
    }
    const char *Type() const override
    {
        return "line_oo";
    }
    void SetGeometry(POINT first, POINT last) override;
    void Show(HDC dc, bool rubber = false) override;
};
