#include "EnemyFactory.h"

std::map<std::string, EnemyCfg> EnemyFactory::cfgs;
static ResMgr* s_resMgr = nullptr;   // init 时缓存

void EnemyFactory::reg(const std::string& name, EnemyType ai, int hp,
                        float speed, int fireRate, int size,
                        const std::string& texKey, const std::string& texPath,
                        std::vector<SDL_Rect> frames)
{
    EnemyCfg cfg;
    cfg.name = name;
    cfg.ai = ai;
    cfg.hp = hp;
    cfg.speed = speed;
    cfg.fireRate = fireRate;
    cfg.size = size;
    cfg.frames = std::move(frames);
    cfg.tex = s_resMgr->loadTexture(texKey, texPath.c_str());
    cfgs[name] = cfg;
}

void EnemyFactory::init(ResMgr& res) {
    s_resMgr = &res;

    // ===== 注册所有怪物类型 =====
    //          名         AI        HP 速度 射速 尺寸  texKey       texPath                               帧数据
    reg("fly", EnemyType::Chaser,
        3, 1.5f, 90, 64,
        "tex_fly", "res/image/monsters/monster_010_fly_hush_1.png",
        { {39,37,18,18}, {71,37,18,18} });

    reg("boss_horf", EnemyType::Turret,
        8, 0, 60, 96,
        "tex_boss", "res/image/monsters/monster_029_horf.png",
        { {0,0,27,29}, {32,0,27,29}, {0,32,27,29}, {32,32,27,29} });
}

Enemy EnemyFactory::create(const std::string& name, float x, float y) {
    return Enemy(x, y, &cfgs.at(name));
}

const EnemyCfg& EnemyFactory::getCfg(const std::string& name) {
    return cfgs.at(name);
}
