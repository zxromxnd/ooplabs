#pragma once
#include "framework.h"

class Shape
{
  protected:
    long xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;

  public:
    virtual ~Shape() = default;
    void Set(long x1, long y1, long x2, long y2);
    RECT Bounds() const;
    virtual void Show(HDC dc) const = 0;
    virtual void ShowRubber(HDC dc) const = 0;
};

class PointShape : public Shape
{
  public:
    void Show(HDC dc) const override;
    void ShowRubber(HDC dc) const override;
};

class LineShape : public Shape
{
  public:
    void Show(HDC dc) const override;
    void ShowRubber(HDC dc) const override;
};

class RectShape : public Shape
{
  public:
    void Show(HDC dc) const override;
    void ShowRubber(HDC dc) const override;
};

class EllipseShape : public Shape
{
  public:
    void Show(HDC dc) const override;
    void ShowRubber(HDC dc) const override;
};
