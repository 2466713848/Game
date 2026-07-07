#include "Player.h"
#include "ResMgr.h"

Player::Player() {}

void Player::init(SDL_Renderer* renderer, ResMgr& resMgr)
{
    tex = resMgr.loadTexture("tex_cha", "res/image/character/character_001_isaac.png");

    int scale = 2;
    int cx = 640, cy = 360;

    dstBody.w = srcBodyIdle.w * scale;
    dstBody.h = srcBodyIdle.h * scale;
    dstBody.x = cx - dstBody.w / 2;
    dstBody.y = cy;

    dstHead.w = srcHead.w * scale;
    dstHead.h = srcHead.h * scale;
    dstHead.x = cx - dstHead.w / 2;
    dstHead.y = cy - dstHead.h + 16;

    updateDst();
}

void Player::draw(SDL_Renderer* renderer)
{
    bool moving = (moveUp || moveDown || moveLeft || moveRight);

    // 选身体帧
    SDL_Rect bodySrc;
    if (!moving) 
    {
        bodySrc = srcBodyIdle;
    }
    else if (moveDown || moveUp) 
    {
        int count = sizeof(srcBodyDown) / sizeof(srcBodyDown[0]);
        int idx = (animFrame / animSpeed) % count;
        bodySrc = srcBodyDown[idx];
    }
    else 
    {  // left or right
        int count = sizeof(srcBodySide) / sizeof(srcBodySide[0]);
        int idx = (animFrame / animSpeed) % count;
        bodySrc = srcBodySide[idx];
    }

    // 选头部
    SDL_Rect headSrc;
    if (moveUp)
    {
        headSrc = srcHeadBack;
    }
    else if (moveDown)
    {
        headSrc = srcHead;
    }
    else if (moveLeft || moveRight)
    {
        headSrc = srcHeadSide;
    }
    else
    {
        headSrc = srcHead;
    }// 静止 / 向下

    // 翻转
    SDL_RendererFlip flip = moveLeft ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

    // 画
    if (flip) 
    {
        SDL_RenderCopyEx(renderer, tex, &bodySrc, &dstBody, 0, nullptr, flip);
        SDL_RenderCopyEx(renderer, tex, &headSrc, &dstHead, 0, nullptr, flip);
    }
    else 
    {
        SDL_RenderCopy(renderer, tex, &bodySrc, &dstBody);
        SDL_RenderCopy(renderer, tex, &headSrc, &dstHead);
    }
}

void Player::handleEvent(const SDL_Event& event)
{
    if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_w) 
        { 
            moveUp = true;    moveDown = false; 
        }
        else if (event.key.keysym.sym == SDLK_a) 
        { 
            moveLeft = true;  moveRight = false; 
        }
        else if (event.key.keysym.sym == SDLK_s) 
        { 
            moveDown = true;  moveUp = false; 
        }
        else if (event.key.keysym.sym == SDLK_d) 
        { moveRight = true; moveLeft = false; 
        }
    }
    else if (event.type == SDL_KEYUP) {
        if (event.key.keysym.sym == SDLK_w)
        {
            moveUp = false;
        }
        else if (event.key.keysym.sym == SDLK_a)
        {
            moveLeft = false;
        }
        else if (event.key.keysym.sym == SDLK_s)
        {
            moveDown = false;
        }
        else if (event.key.keysym.sym == SDLK_d)
        {
            moveRight = false;
        }
    }
}

void Player::update()
{
    if (moveUp)    y -= speed;
    if (moveDown)  y += speed;
    if (moveLeft)  x -= speed;
    if (moveRight) x += speed;

    updateDst();
    updateHitbox();

    // 墙壁碰撞
    const int WALL = 160;              // 墙厚
    const int RW = 1280, RH = 720;   // 房间大小

    if (hitbox.y < WALL)                    y = WALL + (y - hitbox.y);
    if (hitbox.y + hitbox.h > RH - WALL)    y = (RH - WALL) - (hitbox.y + hitbox.h - y);
    if (hitbox.x < WALL)                    x = WALL + (x - hitbox.x);
    if (hitbox.x + hitbox.w > RW - WALL)    x = (RW - WALL) - (hitbox.x + hitbox.w - x);

    updateDst();
    updateHitbox();

    // 动画帧计数
    if (moveUp || moveDown || moveLeft || moveRight)
        animFrame++;
    else
        animFrame = 0;
}

void Player::updateDst()
{
    dstBody.w = srcBodyIdle.w * scale;
    dstBody.h = srcBodyIdle.h * scale;
    dstBody.x = (int)x - dstBody.w / 2;
    dstBody.y = (int)y;

    dstHead.w = srcHead.w * scale;
    dstHead.h = srcHead.h * scale;
    dstHead.x = (int)x - dstHead.w / 2;
    dstHead.y = dstBody.y - dstHead.h + 16;
}

void Player::setPosition(float px, float py) {
    x = px;
    y = py;
    updateDst();
    updateHitbox();
}

void Player::updateHitbox()
{
    hitbox.w = dstBody.w * 0.6f;
    hitbox.h = dstBody.h * 0.4f;
    hitbox.x = dstBody.x + (dstBody.w - hitbox.w) / 2;
    hitbox.y = dstBody.y + dstBody.h - hitbox.h;
}
