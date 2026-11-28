#include "editor.h"
#include <algorithm>
#include <cstdlib>
#include <new>

static POINT CursorPoint(HWND window)
{
    const DWORD position = GetMessagePos();
    POINT point{static_cast<short>(LOWORD(position)),
                static_cast<short>(HIWORD(position))};
    ScreenToClient(window, &point);
    return point;
}

ShapeEditor::ShapeEditor(Shape **shapes, int &size)
    : objects(shapes), count(size)
{
}

ShapeEditor::~ShapeEditor()
{
    delete preview;
}

void ShapeEditor::SetGeometry(Shape &shape, POINT first, POINT last) const
{
    shape.Set(first.x, first.y, last.x, last.y);
}

void ShapeEditor::OnLBdown(HWND window)
{
    Cancel(window);
    if (count == SHAPE_CAPACITY)
    {
        MessageBoxW(window, L"Досягнуто межі: 104 об'єкти.", L"Lab3",
                    MB_OK | MB_ICONINFORMATION);
        return;
    }
    preview = CreateShape();
    if (!preview)
    {
        MessageBoxW(window, L"Недостатньо пам'яті.", L"Lab3",
                    MB_OK | MB_ICONERROR);
        return;
    }
    start = CursorPoint(window);
    SetGeometry(*preview, start, start);
    SetCapture(window);
    InvalidateRect(window, nullptr, FALSE);
}

void ShapeEditor::OnMouseMove(HWND window)
{
    if (!preview)
        return;
    SetGeometry(*preview, start, CursorPoint(window));
    InvalidateRect(window, nullptr, FALSE);
}

void ShapeEditor::OnLBup(HWND window)
{
    if (!preview)
        return;
    SetGeometry(*preview, start, CursorPoint(window));
    objects[count++] = preview;
    preview = nullptr;
    if (GetCapture() == window)
        ReleaseCapture();
    InvalidateRect(window, nullptr, FALSE);
}

void ShapeEditor::Cancel(HWND window)
{
    delete preview;
    preview = nullptr;
    if (GetCapture() == window)
        ReleaseCapture();
    InvalidateRect(window, nullptr, FALSE);
}

void ShapeEditor::OnPaint(HWND window)
{
    PAINTSTRUCT paint{};
    HDC dc = BeginPaint(window, &paint);
    RECT area{};
    GetClientRect(window, &area);
    HDC buffer = CreateCompatibleDC(dc);
    HBITMAP bitmap = CreateCompatibleBitmap(dc, area.right, area.bottom);
    HGDIOBJ oldBitmap = nullptr;
    HDC canvas = dc;
    if (buffer && bitmap)
    {
        oldBitmap = SelectObject(buffer, bitmap);
        canvas = buffer;
    }
    FillRect(canvas, &area,
             static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));
    HGDIOBJ oldPen = SelectObject(canvas, GetStockObject(BLACK_PEN));
    for (int i = 0; i < count; ++i)
        objects[i]->Show(canvas);
    if (preview)
    {
        HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HGDIOBJ previous = SelectObject(canvas, pen);
        int oldMode = SetBkMode(canvas, TRANSPARENT);
        preview->ShowRubber(canvas);
        SetBkMode(canvas, oldMode);
        SelectObject(canvas, previous);
        DeleteObject(pen);
    }
    SelectObject(canvas, oldPen);
    if (canvas == buffer)
    {
        BitBlt(dc, 0, 0, area.right, area.bottom, buffer, 0, 0, SRCCOPY);
        SelectObject(buffer, oldBitmap);
    }
    if (bitmap)
        DeleteObject(bitmap);
    if (buffer)
        DeleteDC(buffer);
    EndPaint(window, &paint);
}

Shape *PointEditor::CreateShape() const
{
    return new (std::nothrow) PointShape;
}

void PointEditor::OnLBdown(HWND window)
{
    ShapeEditor::OnLBdown(window);
    ShapeEditor::OnLBup(window);
}

Shape *LineEditor::CreateShape() const
{
    return new (std::nothrow) LineShape;
}

Shape *RectEditor::CreateShape() const
{
    return new (std::nothrow) RectShape;
}

void EllipseEditor::SetGeometry(Shape &shape, POINT first, POINT last) const
{
    long dx = std::abs(last.x - first.x);
    long dy = std::abs(last.y - first.y);
    shape.Set(first.x - dx, first.y - dy, first.x + dx, first.y + dy);
}

Shape *EllipseEditor::CreateShape() const
{
    return new (std::nothrow) EllipseShape;
}

void RectEditor::SetGeometry(Shape &shape, POINT first, POINT last) const
{
    shape.Set(std::min(first.x, last.x), std::min(first.y, last.y),
              std::max(first.x, last.x), std::max(first.y, last.y));
}
