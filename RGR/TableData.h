#pragma once
#include <filesystem>
#include <string>
#include <vector>

class TableData
{
    std::vector<std::wstring> headers;
    std::vector<std::vector<std::wstring>> rows;
    std::vector<size_t> order;
    int sortColumn = -1;
    int direction = 0;
    void ApplyOrder();

  public:
    void Load(const std::filesystem::path &path);
    void Save(const std::filesystem::path &path) const;
    void Sort(size_t column);
    void Edit(size_t visibleRow, size_t column, std::wstring value);
    size_t RowCount() const
    {
        return rows.size();
    }
    size_t ColumnCount() const
    {
        return headers.size();
    }
    int SortColumn() const
    {
        return sortColumn;
    }
    int Direction() const
    {
        return direction;
    }
    const std::wstring &Header(size_t column) const;
    std::wstring Cell(size_t visibleRow, size_t column) const;
};
