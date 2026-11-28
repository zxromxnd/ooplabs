#pragma once
#include "framework.h"

class Shape;
class ShapeEditor;

class ShapeObjectsEditor
{
    Shape *pcshape[104]{};
    int count = 0;
    ShapeEditor *current = nullptr;
    void Select(HWND window, ShapeEditor *next, const wchar_t *name);

  public:
    ShapeObjectsEditor() = default;
    ~ShapeObjectsEditor();
    ShapeObjectsEditor(const ShapeObjectsEditor &) = delete;
    ShapeObjectsEditor &operator=(const ShapeObjectsEditor &) = delete;
    void StartPointEditor(HWND window);
    void StartLineEditor(HWND window);
    void StartRectEditor(HWND window);
    void StartEllipseEditor(HWND window);
    void OnLBdown(HWND window);
    void OnLBup(HWND window);
    void OnMouseMove(HWND window);
    void OnPaint(HWND window);
    void Cancel(HWND window);
    void Clear(HWND window);
};
