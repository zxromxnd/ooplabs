#include "shape_editor.h"
#include "editor.h"
#include <string>

ShapeObjectsEditor::ShapeObjectsEditor()
    : pcshape(new Shape *[SHAPE_CAPACITY] {})
{
}

ShapeObjectsEditor::~ShapeObjectsEditor()
{
    delete current;
    for (int i = 0; i < count; ++i)
        delete pcshape[i];
    delete[] pcshape;
}

void ShapeObjectsEditor::Select(HWND window, ShapeEditor *next,
                                const wchar_t *name)
{
    Cancel(window);
    delete current;
    current = next;
    std::wstring title = L"Lab2 - ";
    title += name;
    SetWindowTextW(window, title.c_str());
}

void ShapeObjectsEditor::StartPointEditor(HWND window)
{
    Select(window, new PointEditor(pcshape, count), L"Крапка");
}

void ShapeObjectsEditor::StartLineEditor(HWND window)
{
    Select(window, new LineEditor(pcshape, count), L"Лінія");
}

void ShapeObjectsEditor::StartRectEditor(HWND window)
{
    Select(window, new RectEditor(pcshape, count), L"Прямокутник");
}

void ShapeObjectsEditor::StartEllipseEditor(HWND window)
{
    Select(window, new EllipseEditor(pcshape, count), L"Еліпс");
}

void ShapeObjectsEditor::OnLBdown(HWND window)
{
    if (current)
        current->OnLBdown(window);
}

void ShapeObjectsEditor::OnLBup(HWND window)
{
    if (current)
        current->OnLBup(window);
}

void ShapeObjectsEditor::OnMouseMove(HWND window)
{
    if (current)
        current->OnMouseMove(window);
}

void ShapeObjectsEditor::OnPaint(HWND window)
{
    if (current)
        current->OnPaint(window);
    else
    {
        PAINTSTRUCT paint{};
        BeginPaint(window, &paint);
        EndPaint(window, &paint);
    }
}

void ShapeObjectsEditor::Cancel(HWND window)
{
    if (current)
        current->Cancel(window);
}

void ShapeObjectsEditor::Clear(HWND window)
{
    Cancel(window);
    for (int i = 0; i < count; ++i)
    {
        delete pcshape[i];
        pcshape[i] = nullptr;
    }
    count = 0;
    InvalidateRect(window, nullptr, FALSE);
}
