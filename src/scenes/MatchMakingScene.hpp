#ifndef MATCHMAKINGSCENE_HPP
#define MATCHMAKINGSCENE_HPP

#include "../core/scene.hpp"
#include "../core/SceneManager.hpp"

#include "raylib.h"

class MatchmakingScene : public Scene {
private:
    SceneManager& sceneManager;

public:
    MatchmakingScene(SceneManager& manager)
        : sceneManager(manager) {}

    void OnEnter() override {
        TraceLog(LOG_INFO, "Entered Matchmaking");
    }

    void Update(float dt) override {
        if (IsKeyPressed(KEY_ESCAPE)) {
            sceneManager.ChangeScene(SceneID::MENU);
        }
    }

    void Draw() override {
        ClearBackground(BLACK);

        DrawText("MATCHMAKING", 100, 100, 40, WHITE);
        DrawText("Press ESC to return", 100, 160, 20, WHITE);
    }
};

#endif