#include "GameScene.h"
#include"HomeScene.h"
#include "Room.h"
#include "RoomShape.h"
#include <algorithm>
#include <cmath>

GameScene::~GameScene() {
    delete level;
}

void GameScene::init(SDL_Renderer* r, ResMgr* res)
{
    this->renderer = r;
    this->resMgr = res;
    roomTex = resMgr->loadTexture("tex_room", "res/image/backdrop/01_basement.png");
    doorTex = resMgr->loadTexture("tex_door", "res/image/grid/door_01_normaldoor.png");
    BulletFactory::init(*res);
    EnemyFactory::init(*res);

    // 新游戏跳过读档，删除旧存档
    if (newGame) {
        remove("save.dat");
    }

    // 尝试读档
    if (!newGame && tryLoad()) {
        // 读档成功
    }
    else {
        levelSeed = rand();
        srand(levelSeed);
        level = new Level(rand() % 5 + 8);
        currentRoomId = 0;
    }

    player.init(r, *res);
}

void GameScene::handleEvent(const SDL_Event& event)
{
    if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)
    {
        goBack = true;
    }
    player.handleEvent(event);
}

Scene* GameScene::update()
{
    player.update();

    //房间敌人管理
    const RoomNode& room = level->getRoom(currentRoomId);
    if ((room.type == RoomType::Battle || room.type == RoomType::Boss)
        && !room.cleared && enemies.empty()) {
        spawnEnemies(room);
        closeDoors();
    }
    if (!enemies.empty()) {
        for (auto& e : enemies) {
            e.update(player.getX(), player.getY());
            // 炮台射击
            if (e.getType() == EnemyType::Turret && e.wantsToFire()) {
                float dx = player.getX() - e.getX();
                float dy = player.getY() - e.getY();
                float dist = std::sqrt(dx*dx + dy*dy);
                float sp = BulletFactory::getCfg(BulletFactory::TEAR_BOSS).speed;
                enemyBullets.push_back(BulletFactory::create(
                    BulletFactory::TEAR_BOSS,
                    e.getX(), e.getY(),
                    dx / dist * sp, dy / dist * sp));
            }
        }
    }

    // 发射眼泪
    if (tearCooldown > 0) tearCooldown--;

    Dir facing = player.getFacing();
    if (tearCooldown == 0 && player.isShooting()) {
        float tx = player.getX(), ty = player.getY();
        float ts = BulletFactory::getCfg(BulletFactory::TEAR_PLAYER).speed;
        float vx = 0, vy = 0;
        if (facing == Dir::Up)      vy = -ts;
        else if (facing == Dir::Down)  vy = ts;
        else if (facing == Dir::Left)  vx = -ts;
        else if (facing == Dir::Right) vx = ts;
        tears.push_back(BulletFactory::create(BulletFactory::TEAR_PLAYER, tx, ty, vx, vy));
        tearCooldown = 20;
    }

    // 移动眼泪
    const int RW = 1280, RH = 720;
    const int WALL = 160;
    for (auto& t : tears) {
        if (!t.alive) continue;
        t.x += t.vx;
        t.y += t.vy;
        // 撞墙销毁
        if (t.x < WALL || t.x > RW - WALL ||
            t.y < WALL || t.y > RH - WALL)
            t.alive = false;
    }
    // 眼泪击中敌人
    for (auto& t : tears) {
        if (!t.alive) continue;
        SDL_Rect th = { (int)t.x - 16, (int)t.y - 16, 32, 32 };
        for (auto& e : enemies) {
            if (e.isDead()) continue;
            if (SDL_HasIntersection(&th, &e.getHitbox())) {
                t.alive = false;
                e.takeDamage(1);
                break;
            }
        }
    }
    // 清理死亡眼泪
    tears.erase(std::remove_if(tears.begin(), tears.end(),
        [](const Tear& t) { return !t.alive; }), tears.end());

    // 敌人弹幕移动&撞墙
    for (auto& b : enemyBullets) {
        b.x += b.vx;
        b.y += b.vy;
        if (b.x < WALL || b.x > RW - WALL || b.y < WALL || b.y > RW - WALL)
            b.alive = false;
    }
    // 敌人弹幕击中玩家
    SDL_Rect ph = player.getHitbox();
    for (auto& b : enemyBullets) {
        if (!b.alive) continue;
        SDL_Rect bh = { (int)b.x - 16, (int)b.y - 16, 32, 32 };
        if (SDL_HasIntersection(&ph, &bh)) {
            b.alive = false;
            // TODO: player.takeDamage(1);
        }
    }
    enemyBullets.erase(std::remove_if(enemyBullets.begin(), enemyBullets.end(),
        [](const Tear& t) { return !t.alive; }), enemyBullets.end());
    // 清理死亡敌人 + 开门
    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
        [](const Enemy& e) { return e.isDead(); }), enemies.end());
    if (enemies.empty() && (room.type == RoomType::Battle || room.type == RoomType::Boss)) {
        RoomNode& r = level->getRoom(currentRoomId);
        r.cleared = true;
        for (int i = 0; i < 4; i++)
            r.doorOpen[i] = true;
        doSave();                            // 清完存档
    }

    // 进门冷却
    if (doorCooldown > 0) doorCooldown--;

    //门碰撞检测
    if (doorCooldown == 0) {
    const RoomNode& room = level->getRoom(currentRoomId);
    int cw = 640, ch = 360;
    float sx = (float)cw / CORNER.w;
    float sy = (float)ch / CORNER.h;
    int dw = (int)(DOOR.w * sx);
    int dh = (int)(DOOR.h * sy);
    SDL_Rect pHit = player.getHitbox();

    // 检测每个方向
    int nextRoom = -1;
    float newX = 0, newY = 0;

    // 上
    if (room.neighbor[(int)Dir::Up] >= 0 && room.doorOpen[(int)Dir::Up]) {
        SDL_Rect d = { cw - dw / 2, 80, dw, dh };
        if (SDL_HasIntersection(&pHit, &d)) {
            nextRoom = room.neighbor[(int)Dir::Up];
            newX = cw;  newY = ch * 2 - 100;
        }
    }
    // 下
    if (room.neighbor[(int)Dir::Down] >= 0 && room.doorOpen[(int)Dir::Down]) {
        SDL_Rect d = { cw - dw / 2, ch * 2 - dh - 80, dw, dh };
        if (SDL_HasIntersection(&pHit, &d)) {
            nextRoom = room.neighbor[(int)Dir::Down];
            newX = cw;  newY = 100;
        }
    }
    // 左
    if (room.neighbor[(int)Dir::Left] >= 0 && room.doorOpen[(int)Dir::Left]) {
        SDL_Rect d = { 95, ch - dw / 2, dh, dw };     // 旋转后 wh 互换
        if (SDL_HasIntersection(&pHit, &d)) {
            nextRoom = room.neighbor[(int)Dir::Left];
            newX = cw * 2 - 100;  newY = ch;
        }
    }
    // 右
    if (room.neighbor[(int)Dir::Right] >= 0 && room.doorOpen[(int)Dir::Right]) {
        SDL_Rect d = { cw * 2 - dh - 95, ch - dw / 2, dh, dw };
        if (SDL_HasIntersection(&pHit, &d)) {
            nextRoom = room.neighbor[(int)Dir::Right];
            newX = 100;  newY = ch;
        }
    }

    // 切换房间
    if (nextRoom >= 0) {
        // Boss 房清完后出门 → 通关
        if (room.type == RoomType::Boss && room.cleared) {
            remove("save.dat");
            auto* home = new HomeScene();
            home->init(renderer, resMgr);
            return home;
        }
        currentRoomId = nextRoom;
        player.setPosition(newX, newY);
        doorCooldown = 60;
        enemies.clear();
        tears.clear();
    }
    }   // end doorCooldown check

    if (goBack) {
        auto* home = new HomeScene();
        home->init(renderer, resMgr);
        return home;
    }
    return this;
}

void GameScene::render(SDL_Renderer* renderer)
{
    SDL_RenderClear(renderer);

    renderRoom(renderer);
    player.draw(renderer);

    // 画眼泪
    for (auto& t : tears) {
        if (!t.alive) continue;
        const auto& c = BulletFactory::getCfg(t.cfgId);
        int hs = c.size / 2;
        SDL_Rect dst = { (int)t.x - hs, (int)t.y - hs, c.size, c.size };
        SDL_RenderCopy(renderer, c.tex, &c.src, &dst);
    }

    // 画敌人弹幕
    for (auto& b : enemyBullets) {
        if (!b.alive) continue;
        const auto& c = BulletFactory::getCfg(b.cfgId);
        int hs = c.size / 2;
        SDL_Rect dst = { (int)b.x - hs, (int)b.y - hs, c.size, c.size };
        SDL_RenderCopy(renderer, c.tex, &c.src, &dst);
    }

    // 画敌人
    for (auto& e : enemies) {
        if (e.isDead()) continue;
        e.draw(renderer);
    }

    SDL_RenderPresent(renderer);
}

void GameScene::renderRoom(SDL_Renderer* r) {
    int cw = 640;   // 窗口一半宽
    int ch = 360;   // 窗口一半高

    SDL_Rect dstTL = { 0,   0,   cw, ch };
    SDL_Rect dstTR = { cw,  0,   cw, ch };
    SDL_Rect dstBL = { 0,   ch,  cw, ch };
    SDL_Rect dstBR = { cw,  ch,  cw, ch };

    SDL_RenderCopy(r, roomTex, &CORNER, &dstTL);
    SDL_RenderCopyEx(r, roomTex, &CORNER, &dstTR,
        0, nullptr, SDL_FLIP_HORIZONTAL);
    SDL_RenderCopyEx(r, roomTex, &CORNER, &dstBL,
        0, nullptr, SDL_FLIP_VERTICAL);
    SDL_RenderCopyEx(r, roomTex, &CORNER, &dstBR,
        0, nullptr, (SDL_RendererFlip)(SDL_FLIP_HORIZONTAL | SDL_FLIP_VERTICAL));

    // ===== 门 =====
    const RoomNode& room = level->getRoom(currentRoomId);

    float sx = (float)cw / CORNER.w;
    float sy = (float)ch / CORNER.h;
    int dw = (int)(DOOR.w * sx);
    int dh = (int)(DOOR.h * sy);
    int dlw = (int)(DOOR_LEFT.w * sx);
    int dlh = (int)(DOOR_LEFT.h * sy);
    int ulw = (int)(DOOR_UNLOCK.w * sx);   // DOOR_UNLOCK 单独大小
    int ulh = (int)(DOOR_UNLOCK.h * sy);

    // 上墙
    if (room.neighbor[(int)Dir::Up] >= 0) {
        SDL_Rect d = { cw - dw / 2, 50, dw, dh };
        SDL_Rect du = { cw - ulw / 2, 58 + (dh - ulh) / 2, ulw, ulh };
        if (room.doorOpen[(int)Dir::Up]) {
            SDL_RenderCopy(r, doorTex, &DOOR, &d);
            SDL_RenderCopy(r, doorTex, &DOOR_UNLOCK, &du);
        } else {
            SDL_Rect dL = { du.x, du.y, ulw / 2, ulh };
            SDL_Rect dR = { du.x + ulw / 2, du.y, ulw / 2, ulh };
            SDL_RenderCopy(r, doorTex, &DOOR, &d);
            SDL_RenderCopy(r, doorTex, &DOOR_LEFT,  &dL);
            SDL_RenderCopy(r, doorTex, &DOOR_RIGHT, &dR);
        }
    }
    // 下墙
    if (room.neighbor[(int)Dir::Down] >= 0) {
        SDL_Rect d = { cw - dw / 2, ch * 2 - dh - 50, dw, dh };
        SDL_Rect du = { cw - ulw / 2, ch * 2 - dh - 58 + (dh - ulh) / 2, ulw, ulh };
        if (room.doorOpen[(int)Dir::Down]) {
            SDL_RenderCopyEx(r, doorTex, &DOOR, &d, 180, nullptr, SDL_FLIP_NONE);
            SDL_RenderCopyEx(r, doorTex, &DOOR_UNLOCK, &du, 180, nullptr, SDL_FLIP_NONE);
        } else {
            SDL_Rect dL = { du.x + ulw / 2, du.y, ulw / 2, ulh };
            SDL_Rect dR = { du.x, du.y, ulw / 2, ulh };
            SDL_RenderCopyEx(r, doorTex, &DOOR, &d, 180, nullptr, SDL_FLIP_NONE);
            SDL_RenderCopyEx(r, doorTex, &DOOR_LEFT,  &dL, 180, nullptr, SDL_FLIP_NONE);
            SDL_RenderCopyEx(r, doorTex, &DOOR_RIGHT, &dR, 180, nullptr, SDL_FLIP_NONE);
        }
    }
    // 左墙
    if (room.neighbor[(int)Dir::Left] >= 0) {
        SDL_Rect d = { 45, ch - dw / 2, dw, dh };
        SDL_Rect du = { 55 + (dw - ulw) / 2, ch - ulh / 2 - 25, ulw, ulh };
        if (room.doorOpen[(int)Dir::Left]) {
            SDL_RenderCopyEx(r, doorTex, &DOOR, &d, -90, nullptr, SDL_FLIP_NONE);
            SDL_RenderCopyEx(r, doorTex, &DOOR_UNLOCK, &du, -90, nullptr, SDL_FLIP_NONE);
        } else {
            SDL_Rect dL = { du.x + ulw / 2 - 23, du.y + 15, ulw / 2, ulh };
            SDL_Rect dR = { du.x + 13 , du.y - 20, ulw / 2, ulh };
            SDL_RenderCopyEx(r, doorTex, &DOOR, &d, -90, nullptr, SDL_FLIP_NONE);
            SDL_RenderCopyEx(r, doorTex, &DOOR_LEFT,  &dL, -90, nullptr, SDL_FLIP_NONE);
            SDL_RenderCopyEx(r, doorTex, &DOOR_RIGHT, &dR, -90, nullptr, SDL_FLIP_NONE);
        }
    }
    // 右墙
    if (room.neighbor[(int)Dir::Right] >= 0) {
        SDL_Rect d = { cw * 2 - dh - 100, ch - dw / 2, dw, dh };
        SDL_Rect du = { cw * 2 - dh - 110 + (dw - ulw) / 2, ch - ulh / 2 - 25, ulw, ulh };
        if (room.doorOpen[(int)Dir::Right]) {
            SDL_RenderCopyEx(r, doorTex, &DOOR, &d, 90, nullptr, SDL_FLIP_NONE);
            SDL_RenderCopyEx(r, doorTex, &DOOR_UNLOCK, &du, 90, nullptr, SDL_FLIP_NONE);
        } else {
            SDL_Rect dL = { du.x + ulw / 2 - 15, du.y - 18, ulw / 2, ulh };
            SDL_Rect dR = { du.x + 20, du.y + 15, ulw / 2, ulh };
            SDL_RenderCopyEx(r, doorTex, &DOOR, &d, 90, nullptr, SDL_FLIP_NONE);
            SDL_RenderCopyEx(r, doorTex, &DOOR_LEFT,  &dL, 90, nullptr, SDL_FLIP_NONE);
            SDL_RenderCopyEx(r, doorTex, &DOOR_RIGHT, &dR, 90, nullptr, SDL_FLIP_NONE);
        }
    }
}

// ===== 刷怪 =====
void GameScene::spawnEnemies(const RoomNode& room) {
    if (room.type == RoomType::Boss) {
        // 找入口方向
        Dir entrance = Dir::Down;   // 默认
        for (int i = 0; i < 4; i++) {
            if (room.neighbor[i] >= 0) { entrance = (Dir)i; break; }
        }
        // 对面墙放炮台
        float ex = 640, ey = 360;
        float gap = 200;
        if (entrance == Dir::Up)      { ey = 720 - 160; ex = 640 - gap/2; }
        else if (entrance == Dir::Down)  { ey = 160;        ex = 640 - gap/2; }
        else if (entrance == Dir::Left)  { ex = 1280 - 160; ey = 360 - gap/2; }
        else if (entrance == Dir::Right) { ex = 160;        ey = 360 - gap/2; }

        if (entrance == Dir::Up || entrance == Dir::Down)
            { enemies.push_back(EnemyFactory::create("boss_horf", ex, ey));
              enemies.push_back(EnemyFactory::create("boss_horf", ex + gap, ey)); }
        else
            { enemies.push_back(EnemyFactory::create("boss_horf", ex, ey));
              enemies.push_back(EnemyFactory::create("boss_horf", ex, ey + gap)); }
    }
    else {
        int count = 1 + rand() % 3;
        int cx = 640, cy = 360;
        for (int i = 0; i < count; i++) {
            float ex = cx + (float)(rand() % 400 - 200);
            float ey = cy + (float)(rand() % 200 - 100);
            enemies.push_back(EnemyFactory::create("fly", ex, ey));
        }
    }
}

// ===== 关门 =====
void GameScene::closeDoors() {
    RoomNode& r = level->getRoom(currentRoomId);
    for (int i = 0; i < 4; i++)
        r.doorOpen[i] = false;
}

// ===== 存档 =====
void GameScene::doSave() {
    SaveData data = {};
    data.floorSeed = levelSeed;
    data.roomCount = level->roomCount();
    data.currentRoomId = currentRoomId;
    data.playerX = (int)player.getX();
    data.playerY = (int)player.getY();

    for (int i = 0; i < level->roomCount(); i++) {
        const RoomNode& r = level->getRoom(i);
        data.roomCleared[i] = r.cleared;
        data.roomDoorUp[i]    = r.doorOpen[(int)Dir::Up];
        data.roomDoorDown[i]  = r.doorOpen[(int)Dir::Down];
        data.roomDoorLeft[i]  = r.doorOpen[(int)Dir::Left];
        data.roomDoorRight[i] = r.doorOpen[(int)Dir::Right];
    }
    SaveManager::save("save.dat", data);
}

// ===== 读档 =====
bool GameScene::tryLoad() {
    SaveData data;
    if (!SaveManager::exists("save.dat")) return false;
    if (!SaveManager::load("save.dat", data)) return false;

    // 用种子重建关卡
    srand(data.floorSeed);
    levelSeed = data.floorSeed;
    rand();  // 跳过房间数的那次 rand，保证 generate() 得到的序列一致
    level = new Level(data.roomCount);
    currentRoomId = data.currentRoomId;

    // 恢复房间状态
    for (int i = 0; i < data.roomCount; i++) {
        RoomNode& r = level->getRoom(i);
        r.cleared = data.roomCleared[i];
        r.doorOpen[(int)Dir::Up]    = data.roomDoorUp[i];
        r.doorOpen[(int)Dir::Down]  = data.roomDoorDown[i];
        r.doorOpen[(int)Dir::Left]  = data.roomDoorLeft[i];
        r.doorOpen[(int)Dir::Right] = data.roomDoorRight[i];
    }

    player.setPosition((float)data.playerX, (float)data.playerY);
    return true;
}
