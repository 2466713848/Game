#pragma once
#include <SDL.h>
#include "ResMgr.h"
#include <string>
#include <vector>
#include <map>

// 弹幕类型配置
struct BulletCfg {
    SDL_Texture* tex = nullptr;
    SDL_Rect src = {};       // 素材坐标
    float speed = 6;
    int damage = 1;
    int size = 32;           // 渲染大小
};

// 弹幕实例
struct Tear {
    float x, y;
    float vx, vy;
    bool alive = true;
    int cfgId;               // 配置索引
};

// 弹幕工厂
class BulletFactory {
public:
    static void init(ResMgr& res);

    static Tear create(int cfgId, float x, float y, float vx, float vy);
    static const BulletCfg& getCfg(int cfgId);
    static int count();

    // 预定义 ID
    enum { TEAR_PLAYER = 0, TEAR_BOSS = 1 };

private:
    static std::vector<BulletCfg> cfgs;

    static int reg(const std::string& texKey, const std::string& texPath,
                   SDL_Rect src, float speed, int damage, int size);
};
