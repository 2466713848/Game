#include "Projectile.h"

std::vector<BulletCfg> BulletFactory::cfgs;
static ResMgr* s_resMgr = nullptr;

int BulletFactory::reg(const std::string& texKey, const std::string& texPath,
                        SDL_Rect src, float speed, int damage, int size)
{
    BulletCfg cfg;
    cfg.tex = s_resMgr->loadTexture(texKey, texPath.c_str());
    cfg.src = src;
    cfg.speed = speed;
    cfg.damage = damage;
    cfg.size = size;
    cfgs.push_back(cfg);
    return (int)cfgs.size() - 1;
}

void BulletFactory::init(ResMgr& res) {
    s_resMgr = &res;

    // 玩家眼泪
    reg("tex_tear", "res/image/bulletatlas.png",
        { 233, 8, 14, 14 },  7, 1, 32);

    // Boss弹幕
    reg("tex_boss_tear", "res/image/bulletatlas.png",
        { 233, 72, 14, 14 },     3, 1, 32);   
}

Tear BulletFactory::create(int cfgId, float x, float y, float vx, float vy) {
    Tear t;
    t.x = x; t.y = y;
    t.vx = vx; t.vy = vy;
    t.cfgId = cfgId;
    return t;
}

const BulletCfg& BulletFactory::getCfg(int cfgId) {
    return cfgs[cfgId];
}

int BulletFactory::count() {
    return (int)cfgs.size();
}
