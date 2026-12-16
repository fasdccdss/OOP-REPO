#pragma once

#include <stdio.h>
#include <wchar.h>
#include <string>
#include "Shape.h"

class ShapeFileWriter
{
private:
    std::wstring fileName;

public:
    explicit ShapeFileWriter(
        const std::wstring& _fileName = L"shapes.txt")
        : fileName(_fileName)
    {
    }

    bool SaveToFile(
        Shape** shapeArray,
        size_t count,
        size_t* rowsWritten = nullptr)
    {
        if (rowsWritten)
            *rowsWritten = 0;

        if (shapeArray == nullptr && count > 0)
            return false;

        FILE* fout = nullptr;

        errno_t error = _wfopen_s(
            &fout,
            fileName.c_str(),
            L"a, ccs=UTF-8"
        );

        if (error != 0 || fout == nullptr)
            return false;

        size_t written = 0;
        bool success = true;

        for (size_t i = 0; i < count; i++)
        {
            Shape* shape = shapeArray[i];

            if (shape == nullptr)
                continue;

            LongVector2 start = shape->GetStartPoint();
            LongVector2 end = shape->GetEndPoint();

            std::wstring row =
                shape->GetShapeName() + L"\t(" +
                std::to_wstring(start.x) + L", " +
                std::to_wstring(start.y) + L")\t(" +
                std::to_wstring(end.x) + L", " +
                std::to_wstring(end.y) + L")";

            if (fputws(row.c_str(), fout) == WEOF ||
                fputwc(L'\n', fout) == WEOF)
            {
                success = false;
                break;
            }

            written++;
        }

        if (fclose(fout) != 0)
            success = false;

        if (rowsWritten)
            *rowsWritten = written;

        return success;
    }

    bool ClearFile()
    {
        FILE* fout = nullptr;

        errno_t error = _wfopen_s(
            &fout,
            fileName.c_str(),
            L"w, ccs=UTF-8"
        );

        if (error != 0 || fout == nullptr)
            return false;

        return fclose(fout) == 0;
    }
};