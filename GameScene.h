#pragma once
#include "Scene.h"
#include"Player.h"
#include"ResMgr.h"
#include "Room.h"


class GameScene : public Scene {
public:
    void init(SDL_Renderer* renderer, ResMgr* resMgr) override;
    void handleEvent(const SDL_Event& event) override;
    Scene* update() override;
    void render(SDL_Renderer* renderer) override;

private:
    Player player;
    bool goBack;
    SDL_Renderer* renderer = nullptr;
    ResMgr* resMgr = nullptr;

    Level* level = nullptr;
    int currentRoomId = 0;
    int doorCooldown = 0;

    SDL_Texture* roomTex = nullptr;
    SDL_Texture* doorTex = nullptr;

    void renderRoom(SDL_Renderer* r);
};
