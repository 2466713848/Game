#pragma once
#include <SDL.h>
#include "ResMgr.h"

class Scene {
public:
    virtual ~Scene() = default;

    virtual void init(SDL_Renderer* renderer, ResMgr* resMgr) = 0;
    virtual void handleEvent(const SDL_Event& event) = 0;
    virtual Scene* update() = 0;
    virtual void render(SDL_Renderer* renderer) = 0;
};
