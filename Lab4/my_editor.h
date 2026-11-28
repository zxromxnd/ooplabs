#pragma once
#include "shape.h"
#include <memory>

class MyEditor
{
    Shape **objects = nullptr;
    size_t count = 0, capacity = 0;
    std::unique_ptr<Shape> prototype;
    std::unique_ptr<Shape> preview;
    POINT start{};
    void Append(Shape *shape);
    static POINT CursorPoint(HWND window);

  public:
    MyEditor() = default;
    ~MyEditor();
    MyEditor(const MyEditor &) = delete;
    MyEditor &operator=(const MyEditor &) = delete;
    void Start(HWND window, Shape *shape);
    void OnLBdown(HWND window);
    void OnLBup(HWND window);
    void OnMouseMove(HWND window);
    void OnPaint(HWND window);
    void Cancel(HWND window);
    void Clear(HWND window);
    size_t Count() const
    {
        return count;
    }
    const Shape *At(size_t index) const
    {
        return index < count ? objects[index] : nullptr;
    }
};
