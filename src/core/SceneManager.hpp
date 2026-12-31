#ifndef SCENEMANAGER_HPP
#define SCENEMANAGER_HPP

#include "Scene.hpp"
#include "SceneID.hpp"

#include <memory>
#include <utility>
#include <functional>

class SceneManager {
private:
    std::unique_ptr<Scene> currentScene;
    std::unique_ptr<Scene> nextScene;

    std::function<std::unique_ptr<Scene>(SceneID)> factory;

    bool transitionRequested = false;

public:
     void SetFactory(std::function<std::unique_ptr<Scene>(SceneID)> callback) {
        factory = std::move(callback);
    }

    void ChangeScene(SceneID id) {
        nextScene = factory(id);
    }

    void ApplyTransition() {
        if (!nextScene) return;

        if (currentScene)
            currentScene->OnExit();

        currentScene = std::move(nextScene);
        currentScene->OnEnter();
    }

    void Update(float dt) {
        if (currentScene)
            currentScene->Update(dt);

        ApplyTransition();
    }

    void Draw() {
        if (currentScene)
            currentScene->Draw();
    }
};



#endif