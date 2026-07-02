#pragma once
#include "Scene.h"
#include <SDL_ttf.h>

class HomeScene : public Scene {
public:
    void init(SDL_Renderer* renderer, ResMgr* resMgr) override;
    void handleEvent(const SDL_Event& event) override;
    Scene* update() override;
    void render(SDL_Renderer* renderer) override;

private:
    SDL_Renderer* renderer = nullptr;
    ResMgr* resMgr = nullptr;
    SDL_Rect area[2];
    int selected = 0;
    bool doStart = false;
    bool doQuit = false;
};
