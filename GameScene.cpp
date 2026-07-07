#include "GameScene.h"
#include"HomeScene.h"
#include "Room.h"
#include "RoomShape.h"

void GameScene::init(SDL_Renderer* r, ResMgr* res)
{
    this->renderer = r;
    this->resMgr = res;
    roomTex = resMgr->loadTexture("tex_room", "res/image/backdrop/01_basement.png");
    doorTex = resMgr->loadTexture("tex_door", "res/image/grid/door_01_normaldoor.png");

    level = new Level(rand() % 5 + 8);   // 随机 8~12 间
    currentRoomId = 0;                 // 从起点开始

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
        currentRoomId = nextRoom;
        player.setPosition(newX, newY);
        doorCooldown = 60;              // 1 秒冷却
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

    renderRoom(renderer);             // ← 房间
    player.draw(renderer);          // ← 在这里，背景之后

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
            SDL_Rect dL = { cw - dw / 2,       50, dlw, dlh };
            SDL_Rect dR = { cw + dw / 2 - dlw, 50, dlw, dlh };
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
            SDL_Rect dL = { cw - dw / 2,       ch*2 - dlh - 50, dlw, dlh };
            SDL_Rect dR = { cw + dw / 2 - dlw, ch*2 - dlh - 50, dlw, dlh };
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
            SDL_Rect dL = { 45, ch - dw / 2,          dw, dlh };
            SDL_Rect dR = { 45, ch + dw / 2 - dlh,    dw, dlh };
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
            SDL_Rect dL = { cw*2 - dh - 100, ch - dw / 2,          dw, dlh };
            SDL_Rect dR = { cw*2 - dh - 100, ch + dw / 2 - dlh,    dw, dlh };
            SDL_RenderCopyEx(r, doorTex, &DOOR_LEFT,  &dL, 90, nullptr, SDL_FLIP_NONE);
            SDL_RenderCopyEx(r, doorTex, &DOOR_RIGHT, &dR, 90, nullptr, SDL_FLIP_NONE);
        }
    }
}
