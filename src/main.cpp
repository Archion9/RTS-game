#include "raylib.h"

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600


int main(){

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "RTS Game");

    while (!WindowShouldClose())
    { 
        BeginDrawing();
        ClearBackground(WHITE);

        Vector2 textSize = MeasureTextEx(GetFontDefault(), "Hello World!", 20, 1);

       
        DrawText("Hello World!", WINDOW_WIDTH * 0.5f - textSize.x * 0.5f, WINDOW_HEIGHT * 0.5f - textSize.y * 0.5f, 20, BLACK);

        EndDrawing();
    }
    


    CloseWindow();

    return 0;
}