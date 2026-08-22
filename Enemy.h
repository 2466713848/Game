#pragma once
#include <SDL.h>
#include <string>
#include <vector>

enum class EnemyType { Chaser, Turret };

// 怪物类型配置
struct EnemyCfg {
    std::string name;
    EnemyType ai;
    int hp;
    float speed;
    int fireRate;
    int size;                          // 渲染大小
    SDL_Texture* tex = nullptr;        // 工厂加载后填入
    std::vector<SDL_Rect> frames;      // 动画帧
};

class Enemy {
public:
    Enemy(float x, float y, const EnemyCfg* cfg);

    void update(float px, float py);
    void draw(SDL_Renderer* renderer);
    void takeDamage(int dmg);
    bool isDead() const { return hp <= 0; }

    const SDL_Rect& getHitbox() const { return hitbox; }
    EnemyType getType() const { return cfg->ai; }
    bool wantsToFire();

    float getX() const { return x; }
    float getY() const { return y; }

private:
    const EnemyCfg* cfg;
    float x, y;
    int hp;
    int fireCooldown = 0;

    SDL_Rect dst = {};
    SDL_Rect hitbox = {};
    int animFrame = 0;

    void updateDst();
};
