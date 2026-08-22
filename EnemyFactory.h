#pragma once
#include "Enemy.h"
#include "ResMgr.h"
#include <map>

class EnemyFactory {
public:
    // 注册所有类型 + 加载贴图（GameScene::init 调用一次）
    static void init(ResMgr& res);

    // 按名创建敌人
    static Enemy create(const std::string& name, float x, float y);

    // 获取配置（读帧数等）
    static const EnemyCfg& getCfg(const std::string& name);

private:
    static std::map<std::string, EnemyCfg> cfgs;

    static void reg(const std::string& name, EnemyType ai, int hp,
                    float speed, int fireRate, int size,
                    const std::string& texKey, const std::string& texPath,
                    std::vector<SDL_Rect> frames);
};
