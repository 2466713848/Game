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

    // 选身体帧（根据 facing 决定上下/左右，射击朝向优先）
    SDL_Rect bodySrc;
    if (!moving) {
        bodySrc = srcBodyIdle;
    }
    else if (facing == Dir::Up || facing == Dir::Down) {
        int idx = (animFrame / animSpeed) % 10;
        bodySrc = srcBodyDown[idx];
    }
    else {
        int idx = (animFrame / animSpeed) % 10;
        bodySrc = srcBodySide[idx];
    }

    // 选头部（根据 facing）
    SDL_Rect headSrc;
    if (facing == Dir::Up)
        headSrc = srcHeadBack;
    else if (facing == Dir::Left || facing == Dir::Right)
        headSrc = srcHeadSide;
    else
        headSrc = srcHead;

    // 翻转（根据 facing）
    SDL_RendererFlip flip = (facing == Dir::Left) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

    if (flip) {
        SDL_RenderCopyEx(renderer, tex, &bodySrc, &dstBody, 0, nullptr, flip);
        SDL_RenderCopyEx(renderer, tex, &headSrc, &dstHead, 0, nullptr, flip);
    }
    else {
        SDL_RenderCopy(renderer, tex, &bodySrc, &dstBody);
        SDL_RenderCopy(renderer, tex, &headSrc, &dstHead);
    }
}

void Player::handleEvent(const SDL_Event& event)
{
    if (event.type == SDL_KEYDOWN) {
        // 移动：WASD
        if (event.key.keysym.sym == SDLK_w)      { moveUp = true;    moveDown = false; }
        else if (event.key.keysym.sym == SDLK_a) { moveLeft = true;  moveRight = false; }
        else if (event.key.keysym.sym == SDLK_s) { moveDown = true;  moveUp = false; }
        else if (event.key.keysym.sym == SDLK_d) { moveRight = true; moveLeft = false; }

        // 射击方向：箭头键（优先级更高）
        if (event.key.keysym.sym == SDLK_UP)      { shootUp = true;    shootDown = false; }
        else if (event.key.keysym.sym == SDLK_LEFT)  { shootLeft = true;  shootRight = false; }
        else if (event.key.keysym.sym == SDLK_DOWN)  { shootDown = true;  shootUp = false; }
        else if (event.key.keysym.sym == SDLK_RIGHT) { shootRight = true; shootLeft = false; }
    }
    else if (event.type == SDL_KEYUP) {
        // 移动
        if (event.key.keysym.sym == SDLK_w)      moveUp = false;
        else if (event.key.keysym.sym == SDLK_a) moveLeft = false;
        else if (event.key.keysym.sym == SDLK_s) moveDown = false;
        else if (event.key.keysym.sym == SDLK_d) moveRight = false;

        // 射击
        if (event.key.keysym.sym == SDLK_UP)      shootUp = false;
        else if (event.key.keysym.sym == SDLK_LEFT)  shootLeft = false;
        else if (event.key.keysym.sym == SDLK_DOWN)  shootDown = false;
        else if (event.key.keysym.sym == SDLK_RIGHT) shootRight = false;
    }
}

void Player::update()
{
    // 移动
    if (moveUp)    y -= speed;
    if (moveDown)  y += speed;
    if (moveLeft)  x -= speed;
    if (moveRight) x += speed;

    // 朝向：射击键优先
    if (shootUp)        facing = Dir::Up;
    else if (shootDown) facing = Dir::Down;
    else if (shootLeft) facing = Dir::Left;
    else if (shootRight) facing = Dir::Right;
    else if (moveUp)    facing = Dir::Up;
    else if (moveDown)  facing = Dir::Down;
    else if (moveLeft)  facing = Dir::Left;
    else if (moveRight) facing = Dir::Right;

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
