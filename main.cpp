#include <iostream>
#include <raylib.h>
#include "Grid.hpp"
#include <string>


const int ScreenWidth = 1000;
const int ScreenHeight = 1000;
const int CellSize = 10;
const int FPS = 12;
long long Frames = 0;
void GameLoop();

Grid grid = Grid<ScreenWidth, ScreenHeight, CellSize>();

int main()
{
    grid.RandomFill(0.25);

    InitWindow(ScreenWidth, ScreenHeight, "Game of Life");
    SetTargetFPS(FPS);

    GameLoop();

    CloseWindow();
    return 0;
}

void HandleMouseInput(bool& paused)
{
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        Vector2 pos = GetMousePosition();
        grid.GetCell(pos.x / CellSize, pos.y / CellSize)->Set(true);
    }
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
    {
        Vector2 pos = GetMousePosition();
        grid.GetCell(pos.x / CellSize, pos.y / CellSize)->Set(false);
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE))
    {
        paused = !paused;
    }
}

void GameLoop()
{
    bool paused = false;
    while(!WindowShouldClose())
    {
        HandleMouseInput(paused);

        if (!paused)
        {
            grid.Update();
        }

        BeginDrawing();
        ClearBackground(BLACK);
        grid.Draw();
        EndDrawing();
        Frames++;
    }
}
