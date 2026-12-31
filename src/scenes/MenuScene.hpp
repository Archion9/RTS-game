#ifndef MENUSCENE_HPP
#define MENUSCENE_HPP

#include "../core/Scene.hpp"
#include "../core/SceneManager.hpp"	

#include "raylib.h"

class MenuScene : public Scene {
private:
    SceneManager& sceneManager;

public:
    MenuScene(SceneManager& manager)
        : sceneManager(manager) {}

    void OnEnter() override {
        TraceLog(LOG_INFO, "Entered Menu");
    }

    void OnExit() override {
        TraceLog(LOG_INFO, "Exited Menu");
    }

    void Update(float dt) override {
        if (IsKeyPressed(KEY_ENTER)) {
            sceneManager.ChangeScene(SceneID::MATCHMAKING);
        }
    }

    void Draw() override {
        ClearBackground(DARKGRAY);

        DrawText("MAIN MENU", 100, 100, 40, WHITE);
        DrawText("Press ENTER to play", 100, 160, 20, WHITE);
    }
};

#endif