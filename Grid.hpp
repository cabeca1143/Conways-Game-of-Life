#pragma once

#include <random>

#include "Cell.cpp"
#include "raylib.h"

template <int height, int width, int cellSize>
struct Grid
{
    Cell Cells[height/cellSize][width/cellSize];
    int CellActualSize;
    int HeightCount;
    int WidthCount;
    void Draw();
    void Update();
    void UpdateCell(int xIn, int yIn);
    Cell* GetCell(int x, int y);
    void SetCell(int x, int y, bool alive);
    [[nodiscard]] bool IsInBounds(int x, int y) const;
    void RandomFill(float factor);

    explicit Grid()
    {
        CellActualSize = cellSize - 1;
        HeightCount = height/cellSize;
        WidthCount = width/cellSize;
    }
};

template<int height, int width, int cellSize>
void Grid<height, width, cellSize>::Draw()
{
    for(int y = 0; y < HeightCount; y++)
    {
        for(int x = 0; x < WidthCount; x++)
        {
            const Color color = Cells[y][x].Alive ? Color{0, 255, 0, 255} : Color{55, 55, 55, 255};
            DrawRectangle(x * cellSize, y * cellSize, CellActualSize, CellActualSize, color);
        }
    }
}

template<int height, int width, int cellSize>
void Grid<height, width, cellSize>::SetCell(int x, int y, bool alive)
{
    if(!IsInBounds(x, y))
    {
        return;
    }

    Cells[y][x].Set(alive);
}

template<int height, int width, int cellSize>
void Grid<height, width, cellSize>::Update()
{
    for(int y = 0; y < HeightCount; y++)
    {
        for(int x = 0; x < WidthCount; x++)
        {
            Cells[y][x].ApplyState();
        }
    }
    for(int y = 0; y < HeightCount; y++)
    {
        for(int x = 0; x < WidthCount; x++)
        {
            UpdateCell(x, y);
        }
    }
}

template<int height, int width, int cellSize>
Cell* Grid<height, width, cellSize>::GetCell(const int x, const int y)
{
    if(!IsInBounds(x, y))
    {
        return nullptr;
    }
    return &Cells[y][x];
}

template<int height, int width, int cellSize>
void Grid<height, width, cellSize>::UpdateCell(const int xIn, const int yIn)
{
    const static int Offsets[8][2] =
    {
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1},
        {-1, -1},
        {-1, 1},
        {1, -1},
        {1, 1},
    };

    Cell* cell = GetCell(xIn, yIn);
    if(!cell)
    {
        return;
    }

    int aliveNeighbors = 0;
    for(const auto offset : Offsets)
    {
        const int x = (offset[0] + xIn + WidthCount) % WidthCount;
        const int y = (offset[1] + yIn + HeightCount) % HeightCount;

        if(const Cell* neighbor = GetCell(x, y); neighbor->Alive)
        {
            aliveNeighbors++;
        }
    }

    if(cell->Alive)
    {
        if(aliveNeighbors < 2 || aliveNeighbors > 3)
        {
            cell->SetToRemove();
        }
    }
    else if (aliveNeighbors == 3)
    {
        cell->SetToAdd();
    }
}

template<int height, int width, int cellSize>
bool Grid<height, width, cellSize>::IsInBounds(const int x, const int y) const
{
    return x >= 0 && x < WidthCount && y >= 0 && y < HeightCount;
}

template<int height, int width, int cellSize>
void Grid<height, width, cellSize>::RandomFill(const float factor)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<> dis(0, 1);

    for(int y = 0; y < HeightCount; y++)
    {
        for (int x = 0; x < WidthCount; x++)
        {
            GetCell(x, y)->Alive = dis(gen) <= factor;
        }
    }
}
