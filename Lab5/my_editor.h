#pragma once
#include "shape.h"
#include <functional>
#include <memory>
#include <string>

class MyEditor
{
    MyEditor() = default;
    int selected = -1;
    Shape **objects = nullptr;
    size_t count = 0, capacity = 0;
    std::unique_ptr<Shape> prototype;
    std::unique_ptr<Shape> preview;
    POINT start{};
    void Append(Shape *shape);
    static POINT CursorPoint(HWND window);

  public:
    static MyEditor &Instance();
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
    using Factory =
        std::function<std::unique_ptr<Shape>(const std::string &)>;
    void Select(HWND window, int index);
    void Remove(HWND window, size_t index);
    bool Save(const wchar_t *path) const;
    bool Load(HWND window, const wchar_t *path, const Factory &factory);
    size_t Count() const
    {
        return count;
    }
    const Shape *At(size_t index) const
    {
        return index < count ? objects[index] : nullptr;
    }
};
