#include "Enemy.h"
#include <cmath>

Enemy::Enemy(float px, float py, const EnemyCfg* c) : x(px), y(py), cfg(c), hp(c->hp)
{
    int s = cfg->size;
    dst = { (int)x - s/2, (int)y - s/2, s, s };
    hitbox = { dst.x + 8, dst.y + 8, dst.w - 16, dst.h - 16 };
    fireCooldown = (cfg->ai == EnemyType::Turret) ? 30 : 0;
}

bool Enemy::wantsToFire() {
    if (fireCooldown <= 0) {
        fireCooldown = cfg->fireRate;
        return cfg->ai == EnemyType::Turret;
    }
    return false;
}

void Enemy::update(float px, float py)
{
    if (cfg->ai == EnemyType::Chaser) {
        float dx = px - x;
        float dy = py - y;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist > 1) {
            x += dx / dist * cfg->speed;
            y += dy / dist * cfg->speed;
        }
    }

    updateDst();
    animFrame++;
    if (fireCooldown > 0) fireCooldown--;
}

void Enemy::draw(SDL_Renderer* r)
{
    int idx = (animFrame / 12) % cfg->frames.size();
    SDL_Rect src = cfg->frames[idx];
    SDL_RenderCopy(r, cfg->tex, &src, &dst);
}

void Enemy::takeDamage(int dmg) { hp -= dmg; }

void Enemy::updateDst()
{
    dst.x = (int)x - dst.w / 2;
    dst.y = (int)y - dst.h / 2;
    hitbox.x = dst.x + 8;
    hitbox.y = dst.y + 8;
    hitbox.w = dst.w - 16;
    hitbox.h = dst.h - 16;
}
