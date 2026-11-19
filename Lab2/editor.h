#pragma once
#include "shape.h"

constexpr int SHAPE_CAPACITY = 103;

class Editor
{
  public:
    virtual ~Editor() = default;
    virtual void OnLBdown(HWND window) = 0;
    virtual void OnLBup(HWND window) = 0;
    virtual void OnMouseMove(HWND window) = 0;
    virtual void OnPaint(HWND window) = 0;
};

class ShapeEditor : public Editor
{
    Shape **objects;
    int &count;
    Shape *preview = nullptr;
    POINT start{};

  protected:
    virtual Shape *CreateShape() const = 0;
    virtual void SetGeometry(Shape &shape, POINT first, POINT last) const;

  public:
    ShapeEditor(Shape **shapes, int &size);
    ~ShapeEditor() override;
    ShapeEditor(const ShapeEditor &) = delete;
    ShapeEditor &operator=(const ShapeEditor &) = delete;
    void OnLBdown(HWND window) override;
    void OnLBup(HWND window) override;
    void OnMouseMove(HWND window) override;
    void OnPaint(HWND window) override;
    void Cancel(HWND window);
};

class PointEditor : public ShapeEditor
{
  protected:
    Shape *CreateShape() const override;

  public:
    using ShapeEditor::ShapeEditor;
    void OnLBdown(HWND window) override;
};

class LineEditor : public ShapeEditor
{
  protected:
    Shape *CreateShape() const override;

  public:
    using ShapeEditor::ShapeEditor;
};

class RectEditor : public ShapeEditor
{
  protected:
    Shape *CreateShape() const override;
    void SetGeometry(Shape &shape, POINT first, POINT last) const override;

  public:
    using ShapeEditor::ShapeEditor;
};

class EllipseEditor : public ShapeEditor
{
  protected:
    Shape *CreateShape() const override;
    void SetGeometry(Shape &shape, POINT first, POINT last) const override;

  public:
    using ShapeEditor::ShapeEditor;
};
