#include "my_editor.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>

void MyEditor::Select(HWND window, int index)
{
    selected =
        index >= 0 && static_cast<size_t>(index) < count ? index : -1;
    InvalidateRect(window, nullptr, FALSE);
}
void MyEditor::Remove(HWND window, size_t index)
{
    if (index >= count)
        return;
    Cancel(window);
    delete objects[index];
    for (size_t i = index + 1; i < count; ++i)
        objects[i - 1] = objects[i];
    --count;
    selected = -1;
    InvalidateRect(window, nullptr, FALSE);
}
bool MyEditor::Save(const wchar_t *path) const
{
    std::ofstream file{std::filesystem::path(path)};
    if (!file)
        return false;
    file << "type x1 y1 x2 y2\n";
    for (size_t i = 0; i < count; ++i)
    {
        RECT b = objects[i]->Bounds();
        file << objects[i]->Type() << ' ' << b.left << ' ' << b.top << ' '
             << b.right << ' ' << b.bottom << '\n';
    }
    file.flush();
    return static_cast<bool>(file);
}
bool MyEditor::Load(HWND window, const wchar_t *path,
                    const Factory &factory)
{
    std::ifstream file{std::filesystem::path(path)};
    std::string line;
    if (!std::getline(file, line) || line != "type x1 y1 x2 y2")
        return false;
    std::vector<std::unique_ptr<Shape>> loaded;
    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        std::istringstream row(line);
        std::string type, extra;
        long x1, y1, x2, y2;
        if (!(row >> type >> x1 >> y1 >> x2 >> y2) || (row >> extra))
            return false;
        for (long coordinate : {x1, y1, x2, y2})
            if (coordinate < -1000000 || coordinate > 1000000)
                return false;
        auto shape = factory(type);
        if (!shape || loaded.size() >= 10000)
            return false;
        shape->Set(x1, y1, x2, y2);
        loaded.push_back(std::move(shape));
    }
    if (file.bad())
        return false;
    auto next = std::make_unique<Shape *[]>(loaded.size());
    for (size_t i = 0; i < loaded.size(); ++i)
        next[i] = loaded[i].release();
    Clear(window);
    delete[] objects;
    objects = next.release();
    count = loaded.size();
    capacity = count;
    InvalidateRect(window, nullptr, FALSE);
    return true;
}
