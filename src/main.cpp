#include "raylib.h"

#include "core/SceneManager.hpp"

#include "scenes/MenuScene.hpp"
#include "scenes/MatchmakingScene.hpp"
//#include "scenes/EditorScene.hpp"
//#include "scenes/GameScene.hpp"

#include <memory>

int main() {
    InitWindow(1280, 720, "RTS Game");
    SetTargetFPS(60);

    SceneManager sceneManager;

    sceneManager.SetFactory(
        [&sceneManager](SceneID id) -> std::unique_ptr<Scene> {
            switch (id) {
                case SceneID::MENU:
                    return std::make_unique<MenuScene>(sceneManager);

                case SceneID::MATCHMAKING:
                    return std::make_unique<MatchmakingScene>(sceneManager);

                // case SceneID::Editor:
                //     return std::make_unique<EditorScene>(sceneManager);

                // case SceneID::Game:
                //     return std::make_unique<GameScene>(sceneManager);
            }

            return nullptr;
        }
    );

    sceneManager.ChangeScene(SceneID::MENU);
    sceneManager.ApplyTransition();

    while (!WindowShouldClose()) {
        sceneManager.Update(GetFrameTime());

        BeginDrawing();
        sceneManager.Draw();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
// #include <raylib.h>
// #include <iostream>
// #include "tools/AStar/AStar.hpp"
// #include "map_info.hpp"
// #include "entity/infantry.hpp" 
// #define WINDOW_WIDTH 800
// #define WINDOW_HEIGHT 600


// int DrawGrid2D(int cols, int rows, int cellSize, Camera2D camera, Vector2 screenSize);

// Rectangle GetCameraWorldRect(Camera2D camera, Vector2 screenSize)
// {
//     Vector2 topLeft = GetScreenToWorld2D((Vector2){0, 0}, camera);
//     Vector2 bottomRight = GetScreenToWorld2D(screenSize, camera);

//     return (Rectangle){
//         topLeft.x,
//         topLeft.y,
//         bottomRight.x - topLeft.x,
//         bottomRight.y - topLeft.y
//     };
// }

// int main(){
//     Camera2D camera {  };
//     camera.target = { 0.0f, 0.0f };
//     camera.offset = { 0.0f, 0.0f };
//     camera.zoom = 1.0f;
//     camera.rotation = 0.0f;
    
//     MapSize mapSize= MapSize::LARGE;

//     Infantry soldier("Swordsman", 1);  
//     Infantry soldier2("Swordsman", 1);  
//     Infantry soldier3("Swordsman", 1);  
//     int soldierId = soldier.GetId();
//     int soldierId2 = soldier2.GetId();
//     std::cout << soldier.GetId() << " " <<  soldier2.GetId()  << std::endl;
//       std::cout << soldierId2 << std::endl;

//     AStar::PathFinder pathFinder;
//     pathFinder.SetWorldSize({(int)mapSize, (int)mapSize});
//     for (int i = 0; i < 7; i++)
//     {
//         pathFinder.AddCollision({6, i});
//     }
//     pathFinder.AddCollision({5, 7});
//     pathFinder.AddCollision({6, 7});

//     auto path = pathFinder.FindPath({0,0}, {24, 3});
    
//     //SetTraceLogLevel(LOG_NONE);
//     InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "RTS Game");
//     SetTargetFPS(60);


//     while (!WindowShouldClose())
//     { 

//         if (IsKeyDown(KEY_D))
//         {
//             camera.target.x += 500 * GetFrameTime();
//         }
//         if (IsKeyDown(KEY_A))
//         {
//             camera.target.x -= 500 * GetFrameTime();
//         }
//         if (IsKeyDown(KEY_S))
//         {
//             camera.target.y += 500 * GetFrameTime();
//         }
//         if (IsKeyDown(KEY_W))
//         {
//             camera.target.y -= 500 * GetFrameTime();
//         }
//         if(IsKeyDown(KEY_G)){
//             camera.zoom -= 1 * GetFrameTime();
//         }
//            if(IsKeyDown(KEY_Z)){
//             camera.zoom += 1 * GetFrameTime();
//         }

//         BeginDrawing();
//         ClearBackground(WHITE);
//         BeginMode2D(camera);
        
        
        
//         for (auto wall : pathFinder.GetWalls())
//         {
//             DrawRectangle(wall.x * TILE_SIZE, wall.y * TILE_SIZE, TILE_SIZE ,TILE_SIZE, YELLOW);
//         }
//         for (auto const& p : pathFinder.debugOpenSet)
//         {
//             DrawRectangle(
//                 p.x * TILE_SIZE,
//                 p.y * TILE_SIZE,
//                 TILE_SIZE,
//                 TILE_SIZE,
//                 BLUE
//             );
//         }
        

//         for (auto const& p : pathFinder.debugClosedSet)
//         {
//             DrawRectangle(
//                 p.x * TILE_SIZE,
//                 p.y * TILE_SIZE,
//                 TILE_SIZE,
//                 TILE_SIZE,
//                 GRAY
//             );
//         }
//         for (size_t i = 0; i < path.size(); i++)
//         {
//             if(i == path.size() - 1){
//                  DrawRectangle(path[i].x * TILE_SIZE, path[i].y * TILE_SIZE, TILE_SIZE, TILE_SIZE, GREEN);
//             }else if(i == 0){
//                  DrawRectangle(path[i].x * TILE_SIZE, path[i].y * TILE_SIZE, TILE_SIZE, TILE_SIZE, ORANGE);
//             }else{
//                  DrawRectangle(path[i].x * TILE_SIZE, path[i].y * TILE_SIZE, TILE_SIZE, TILE_SIZE, PURPLE);
//             }
//         }
        
//         // for (auto p : path)
//         // {
//         //     if(p == *path.end()){
//         //         DrawRectangle(p.x * TILE_SIZE, p.y * TILE_SIZE, TILE_SIZE, TILE_SIZE, RED);
//         //     }else{
//         //         DrawRectangle(p.x * TILE_SIZE, p.y * TILE_SIZE, TILE_SIZE, TILE_SIZE, PURPLE);
//         //     }
//         // }
        
//         int DrawCount = DrawGrid2D(mapSize, mapSize, 20, camera, (Vector2){WINDOW_WIDTH, WINDOW_HEIGHT});
        
//         EndMode2D();
//         DrawText(TextFormat("Lines drawn count: %d", DrawCount), 20, 20, 20, BLUE);
//         DrawFPS(20,50);

//         // Vector2 textSize = MeasureTextEx(GetFontDefault(), "Hello World!", 20, 1);
//         // DrawText("Hello World!", WINDOW_WIDTH * 0.5f - textSize.x * 0.5f, WINDOW_HEIGHT * 0.5f - textSize.y * 0.5f, 20, BLACK);

//         EndDrawing();
//     }   

//     CloseWindow();

//     return 0;
// }

// int DrawGrid2D(int cols, int rows, int cellSize, Camera2D camera, Vector2 screenSize)
// {
//     int count = 0;
//     Rectangle view = GetCameraWorldRect(camera, screenSize);

    
//     int startX = (int)(view.x / cellSize) - 1;
//     int endX   = (int)((view.x + view.width) / cellSize) + 1;

//     int startY = (int)(view.y / cellSize) - 1;
//     int endY   = (int)((view.y + view.height) / cellSize) + 1;

//     startX = (startX < 0) ? 0 : startX;
//     startY = (startY < 0) ? 0 : startY;
//     endX = (endX > cols) ? cols : endX;
//     endY = (endY > rows) ? rows : endY;

//     if(endX < 0 || endY < 0 || startX > cols ||startY > rows) return 0;
    
//     for (int x = startX; x <= endX; x++)
//     {
//         int px = x * cellSize;
//         DrawLine(px, startY * cellSize, px, endY * cellSize, RED);
//         count++;
//     }

//     for (int y = startY; y <= endY; y++)
//     {
//         int py = y * cellSize;
//         DrawLine(startX * cellSize, py, endX * cellSize, py, RED);
//         count++;
//     }
//     return count;
// }