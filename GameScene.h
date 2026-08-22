#pragma once
#include "Scene.h"
#include"Player.h"
#include"ResMgr.h"
#include "Room.h"
#include "Projectile.h"
#include "EnemyFactory.h"
#include "SaveManager.h"
#include <vector>

class GameScene : public Scene {
public:
    ~GameScene();
    void init(SDL_Renderer* renderer, ResMgr* resMgr) override;
    bool newGame = false;   // true=忽略存档，强制新游戏
    void handleEvent(const SDL_Event& event) override;
    Scene* update() override;
    void render(SDL_Renderer* renderer) override;

private:
    Player player;
    bool goBack = false;
    SDL_Renderer* renderer = nullptr;
    ResMgr* resMgr = nullptr;

    Level* level = nullptr;
    int currentRoomId = 0;
    int doorCooldown = 0;
    int levelSeed = 0;               // 关卡随机种子

    SDL_Texture* roomTex = nullptr;
    SDL_Texture* doorTex = nullptr;
    std::vector<Tear> tears;
    int tearCooldown = 0;

    std::vector<Tear> enemyBullets;
    std::vector<Enemy> enemies;

    void renderRoom(SDL_Renderer* r);
    void spawnEnemies(const RoomNode& room);
    void closeDoors();
    void doSave();                              // 存档
    bool tryLoad();                             // 读档，返回是否成功
};
