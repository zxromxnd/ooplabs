#include "application.h"
#include "cube_shape.h"
#include "ellipse_shape.h"
#include "line_oo_shape.h"
#include "line_shape.h"
#include "point_shape.h"
#include "rect_shape.h"
#include <commdlg.h>

void Application::RefreshTable()
{
    if (!table.IsOpen())
        return;
    std::vector<TableRow> rows;
    for (size_t i = 0; i < editor.Count(); ++i)
    {
        const Shape *shape = editor.At(i);
        RECT b = shape->Bounds();
        rows.push_back({shape->Name(), b.left, b.top, b.right, b.bottom});
    }
    table.SetRows(rows);
}
void Application::FileCommand(HWND window, bool save)
{
    wchar_t path[MAX_PATH] = L"objects.txt";
    OPENFILENAMEW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = window;
    dialog.lpstrFilter = L"Текстові файли (*.txt)\0*.txt\0Усі файли\0*.*\0";
    dialog.lpstrFile = path;
    dialog.nMaxFile = MAX_PATH;
    dialog.lpstrDefExt = L"txt";
    dialog.Flags = OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR |
                   (save ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
    if (!(save ? GetSaveFileNameW(&dialog) : GetOpenFileNameW(&dialog)))
        return;
    auto factory = [](const std::string &type) -> std::unique_ptr<Shape> {
        std::unique_ptr<Shape> prototypes[]{
            std::make_unique<PointShape>(),
            std::make_unique<LineShape>(),
            std::make_unique<RectShape>(),
            std::make_unique<EllipseShape>(),
            std::make_unique<LineOOShape>(),
            std::make_unique<CubeShape>()};
        for (auto &shape : prototypes)
            if (type == shape->Type())
                return std::move(shape);
        return nullptr;
    };
    bool result =
        save ? editor.Save(path) : editor.Load(window, path, factory);
    if (!result)
        MessageBoxW(
            window,
            L"Не вдалося обробити файл. Перевірте шлях і формат даних.",
            L"Lab5", MB_OK | MB_ICONERROR);
    RefreshTable();
}
