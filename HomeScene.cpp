#include "HomeScene.h"
#include "GameScene.h"
#include "SaveManager.h"

void HomeScene::init(SDL_Renderer* r, ResMgr* res) {
    renderer = r;
    resMgr = res;

    resMgr->loadTexture("bg_home", "res/image/background/bg1.png");
    resMgr->loadFont("font_cn", "res/ttf/FZG_CN.ttf", 28);

    hasSave = SaveManager::exists("save.dat");

    // 开始游戏
    resMgr->loadText("txt_start", "font_cn", "开始游戏", { 255,255,255,255 });
    // 继续游戏：有存档白色，无存档灰色
    SDL_Color cc = hasSave ? SDL_Color{255,255,255,255} : SDL_Color{80,80,80,255};
    resMgr->loadText("txt_continue", "font_cn", "继续游戏", cc);
    // 退出游戏
    resMgr->loadText("txt_quit", "font_cn", "退出游戏", { 255,255,255,255 });

    area[0] = { 960, 140, 320, 120 };   // 开始 — 上移
    area[1] = { 960, 300, 320, 120 };   // 继续 — 中间
    area[2] = { 960, 460, 320, 120 };   // 退出 — 下移
}

void HomeScene::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_UP)
            selected = (selected - 1 + 3) % 3;
        else if (event.key.keysym.sym == SDLK_DOWN)
            selected = (selected + 1) % 3;
        else if (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_SPACE) {
            if (selected == 0)
                doStart = true;
            else if (selected == 1 && hasSave)
                doContinue = true;
            else if (selected == 2)
                doQuit = true;
        }
    }
}

Scene* HomeScene::update() {
    if (doQuit)     return nullptr;
    if (doStart || doContinue) {
        GameScene* game = new GameScene();
        if (doStart) game->newGame = true;    // 开始游戏=新游戏
        game->init(renderer, resMgr);
        return game;
    }
    return this;
}

void HomeScene::render(SDL_Renderer* r) {
    SDL_RenderClear(r);

    SDL_Rect full = { 0, 0, 1280, 720 };
    SDL_RenderCopy(r, resMgr->getTexture("bg_home"), nullptr, &full);

    SDL_RenderCopy(r, resMgr->getTexture("txt_start"),    nullptr, &area[0]);
    SDL_RenderCopy(r, resMgr->getTexture("txt_continue"), nullptr, &area[1]);
    SDL_RenderCopy(r, resMgr->getTexture("txt_quit"),     nullptr, &area[2]);

    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_RenderDrawRect(r, &area[selected]);

    SDL_RenderPresent(r);
}
