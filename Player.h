#pragma once

#include<SDL_image.h>
#include"ResMgr.h"
#include"Room.h"

class Player {
public:
    Player();
    void init(SDL_Renderer* renderer, ResMgr& resMgr);
    void draw(SDL_Renderer* renderer);
    void handleEvent(const SDL_Event& event);
    void update();
    void setPosition(float px, float py);
    SDL_Rect getHitbox() const { return hitbox; }
    float getX() const { return x; }
    float getY() const { return y; }
    Dir getFacing() const { return facing; }
    bool isShooting() const { return shootUp || shootDown || shootLeft || shootRight; }

private:
    SDL_Texture* tex = nullptr;

    float x = 640, y = 360;
    int speed = 4;

    // 头部
    SDL_Rect srcHead = { 2, 2, 28, 24 };
    SDL_Rect srcHeadBlink = { 34, 2, 28, 24 };
    SDL_Rect srcHeadSide = { 66, 2, 28, 24 };
    SDL_Rect srcHeadSideBlink = { 98, 2, 28, 24 };
    SDL_Rect srcHeadBack = { 130, 2, 28, 24 };
    SDL_Rect srcHeadBackBlink = { 162, 2, 28, 24 };

    // 身体：静止
    SDL_Rect srcBodyIdle = { 7, 44, 17, 14 };

    // 身体：向上下走
    SDL_Rect srcBodyDown[10] = {
        { 199, 12, 17, 14 },
        { 230, 12, 17, 14 },
        { 7, 44, 17, 14 },
        { 39, 44, 17, 14 },
        { 72, 44, 17, 14 },
        { 103, 44, 17, 14 },
        { 135, 44, 17, 14 },
        { 167, 44, 17, 14 },
        { 199, 44, 17, 14 },
        { 230, 44, 17, 14 },
    };

    // 身体：左右走
    SDL_Rect srcBodySide[10] = {
        { 7, 76, 17, 14 },
        { 39, 76, 17, 14 },
        { 72, 76, 17, 14 },
        { 103, 76, 17, 14 },
        { 135, 76, 17, 14 },
        { 167, 76, 17, 14 },
        { 199, 76, 17, 14 },
        { 230, 76, 17, 14 },
        { 7, 107, 17, 14 },
        { 39, 107, 17, 14 },
    };

    // 目标位置
    SDL_Rect dstBody = {};
    SDL_Rect dstHead = {};

    int partW = 32, partH = 32, scale = 3;

    void updateDst();

    bool moveUp = false, moveDown = false, moveLeft = false, moveRight = false;
    bool shootUp = false, shootDown = false, shootLeft = false, shootRight = false;
    Dir facing = Dir::Down;

    // 动画
    int animFrame = 0;
    int animSpeed = 6;       // 每 6 帧切一张

    // 碰撞
    SDL_Rect hitbox = {};
    void updateHitbox();
};
