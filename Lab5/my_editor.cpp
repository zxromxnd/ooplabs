#include "my_editor.h"
#include <algorithm>

MyEditor &MyEditor::Instance()
{
    static MyEditor instance;
    return instance;
}

MyEditor::~MyEditor()
{
    for (size_t i = 0; i < count; ++i)
        delete objects[i];
    delete[] objects;
}

void MyEditor::Append(Shape *shape)
{
    if (count == capacity)
    {
        size_t nextCapacity = capacity ? capacity * 2 : 16;
        auto next = std::make_unique<Shape *[]>(nextCapacity);
        for (size_t i = 0; i < count; ++i)
            next[i] = objects[i];
        delete[] objects;
        objects = next.release();
        capacity = nextCapacity;
    }
    objects[count++] = shape;
}

POINT MyEditor::CursorPoint(HWND window)
{
    const DWORD position = GetMessagePos();
    POINT point{static_cast<short>(LOWORD(position)),
                static_cast<short>(HIWORD(position))};
    ScreenToClient(window, &point);
    return point;
}

void MyEditor::Start(HWND window, Shape *shape)
{
    std::unique_ptr<Shape> next(shape);
    Cancel(window);
    prototype = std::move(next);
}

void MyEditor::OnLBdown(HWND window)
{
    Cancel(window);
    if (!prototype)
        return;
    preview.reset(prototype->Clone());
    start = CursorPoint(window);
    preview->SetGeometry(start, start);
    SetCapture(window);
    if (preview->IsPoint())
        OnLBup(window);
    InvalidateRect(window, nullptr, FALSE);
}

void MyEditor::OnMouseMove(HWND window)
{
    if (!preview)
        return;
    preview->SetGeometry(start, CursorPoint(window));
    InvalidateRect(window, nullptr, FALSE);
}

void MyEditor::OnLBup(HWND window)
{
    if (!preview)
        return;
    preview->SetGeometry(start, CursorPoint(window));
    Append(preview.get());
    preview.release();
    if (GetCapture() == window)
        ReleaseCapture();
    InvalidateRect(window, nullptr, FALSE);
}

void MyEditor::Cancel(HWND window)
{
    preview.reset();
    if (GetCapture() == window)
        ReleaseCapture();
    InvalidateRect(window, nullptr, FALSE);
}

void MyEditor::Clear(HWND window)
{
    Cancel(window);
    for (size_t i = 0; i < count; ++i)
        delete objects[i];
    count = 0;
    selected = -1;
    InvalidateRect(window, nullptr, FALSE);
}

void MyEditor::OnPaint(HWND window)
{
    PAINTSTRUCT paint{};
    HDC dc = BeginPaint(window, &paint);
    RECT area{};
    GetClientRect(window, &area);
    HDC buffer = CreateCompatibleDC(dc);
    HBITMAP bitmap = CreateCompatibleBitmap(dc, std::max(1L, area.right),
                                            std::max(1L, area.bottom));
    HGDIOBJ oldBitmap = nullptr;
    HDC canvas = dc;
    if (buffer && bitmap)
    {
        oldBitmap = SelectObject(buffer, bitmap);
        canvas = buffer;
    }
    FillRect(canvas, &area,
             static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));
    auto oldPen = SelectObject(canvas, GetStockObject(BLACK_PEN));
    for (size_t i = 0; i < count; ++i)
        objects[i]->Show(canvas);
    if (selected >= 0 && static_cast<size_t>(selected) < count)
    {
        RECT box = objects[selected]->Bounds();
        if (box.left > box.right)
            std::swap(box.left, box.right);
        if (box.top > box.bottom)
            std::swap(box.top, box.bottom);
        InflateRect(&box, 9, 9);
        HPEN pen = CreatePen(PS_DOT, 1, RGB(0, 80, 220));
        auto previous = SelectObject(canvas, pen);
        auto brush = SelectObject(canvas, GetStockObject(NULL_BRUSH));
        Rectangle(canvas, box.left, box.top, box.right, box.bottom);
        SelectObject(canvas, brush);
        SelectObject(canvas, previous);
        DeleteObject(pen);
    }
    if (preview)
    {
        HPEN pen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
        auto previous = SelectObject(canvas, pen);
        int oldMode = SetBkMode(canvas, TRANSPARENT);
        preview->Show(canvas, true);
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
