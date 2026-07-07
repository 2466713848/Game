#include "HomeScene.h"
#include"GameScene.h"

void HomeScene::init(SDL_Renderer* r, ResMgr* res) {
    renderer = r;
    resMgr = res;

    resMgr->loadTexture("bg_home", "res/image/background/bg1.png");
    resMgr->loadFont("font_cn", "res/ttf/FZG_CN.ttf", 28);

    SDL_Color w = { 255, 255, 255, 255 };
    resMgr->loadText("txt_start", "font_cn", "开始游戏", w);
    resMgr->loadText("txt_quit", "font_cn", "退出游戏", w);

    area[0] = { 960, 200, 320, 120 };
    area[1] = { 960, 400, 320, 120 };
}

void HomeScene::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_UP) 
        {
            selected = (selected - 1 + 2) % 2;
        }
        else if (event.key.keysym.sym == SDLK_DOWN) 
        {
            selected = (selected + 1) % 2;
        }
        else if (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_SPACE)
        {
            if (selected == 0)
            {
                doStart = true;
            }
            else
            {
                doQuit = true;
            }
        }
    }
}

Scene* HomeScene::update() {
    if (doQuit) { 
        return nullptr; 
    }
    if (doStart)
    {
        GameScene* game = new GameScene();
        game->init(renderer, resMgr);
        return game;
    }
    return this;
}

void HomeScene::render(SDL_Renderer* r) {
    SDL_RenderClear(r);

    SDL_Rect full = { 0, 0, 1280, 720 };
    SDL_RenderCopy(r, resMgr->getTexture("bg_home"), nullptr, &full);

    SDL_RenderCopy(r, resMgr->getTexture("txt_start"), nullptr, &area[0]);
    SDL_RenderCopy(r, resMgr->getTexture("txt_quit"), nullptr, &area[1]);

    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_RenderDrawRect(r, &area[selected]);

    SDL_RenderPresent(r);
}
