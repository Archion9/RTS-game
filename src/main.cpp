#include <raylib.h>

#include "map_info.hpp"

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600


int DrawGrid2D(int cols, int rows, int cellSize, Camera2D camera, Vector2 screenSize);

Rectangle GetCameraWorldRect(Camera2D camera, Vector2 screenSize)
{
    Vector2 topLeft = GetScreenToWorld2D((Vector2){0, 0}, camera);
    Vector2 bottomRight = GetScreenToWorld2D(screenSize, camera);

    return (Rectangle){
        topLeft.x,
        topLeft.y,
        bottomRight.x - topLeft.x,
        bottomRight.y - topLeft.y
    };
}

int main(){

    Camera2D camera {  };
    camera.target = { 0.0f, 0.0f };
    camera.offset = { 0.0f, 0.0f };
    camera.zoom = 1.0f;
    camera.rotation = 0.0f;
    
    MapSize mapSize= MapSize::LARGE;
    

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "RTS Game");
    SetTargetFPS(60);


    while (!WindowShouldClose())
    { 

        if (IsKeyDown(KEY_D))
        {
            camera.target.x += 500 * GetFrameTime();
        }
        if (IsKeyDown(KEY_A))
        {
            camera.target.x -= 500 * GetFrameTime();
        }
        if (IsKeyDown(KEY_S))
        {
            camera.target.y += 500 * GetFrameTime();
        }
        if (IsKeyDown(KEY_W))
        {
            camera.target.y -= 500 * GetFrameTime();
        }
        if(IsKeyDown(KEY_G)){
            camera.zoom -= 1 * GetFrameTime();
        }
           if(IsKeyDown(KEY_Z)){
            camera.zoom += 1 * GetFrameTime();
        }

        BeginDrawing();
        ClearBackground(WHITE);
        BeginMode2D(camera);
        
        
        int DrawCount = DrawGrid2D(mapSize, mapSize, 20, camera, (Vector2){WINDOW_WIDTH, WINDOW_HEIGHT});
        
        EndMode2D();
        DrawText(TextFormat("Lines drawed count: %d", DrawCount), 20, 20, 20, BLUE);
        DrawFPS(20,50);

        // Vector2 textSize = MeasureTextEx(GetFontDefault(), "Hello World!", 20, 1);
        // DrawText("Hello World!", WINDOW_WIDTH * 0.5f - textSize.x * 0.5f, WINDOW_HEIGHT * 0.5f - textSize.y * 0.5f, 20, BLACK);

        EndDrawing();
    }
    


    CloseWindow();

    return 0;
}

int DrawGrid2D(int cols, int rows, int cellSize, Camera2D camera, Vector2 screenSize)
{
    int count = 0;
    Rectangle view = GetCameraWorldRect(camera, screenSize);

    
    int startX = (int)(view.x / cellSize) - 1;
    int endX   = (int)((view.x + view.width) / cellSize) + 1;

    int startY = (int)(view.y / cellSize) - 1;
    int endY   = (int)((view.y + view.height) / cellSize) + 1;

    startX = (startX < 0) ? 0 : startX;
    startY = (startY < 0) ? 0 : startY;
    endX = (endX > cols) ? cols : endX;
    endY = (endY > rows) ? rows : endY;

    if(endX < 0 || endY < 0 || startX > cols ||startY > rows) return 0;
    
    for (int x = startX; x <= endX; x++)
    {
        int px = x * cellSize;
        DrawLine(px, startY * cellSize, px, endY * cellSize, RED);
        count++;
    }

    for (int y = startY; y <= endY; y++)
    {
        int py = y * cellSize;
        DrawLine(startX * cellSize, py, endX * cellSize, py, RED);
        count++;
    }
    return count;
}