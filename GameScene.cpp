#include "GameScene.h"
#include"HomeScene.h"

void GameScene::init(SDL_Renderer* r, ResMgr* res)
{
    renderer = renderer;
    resMgr = resMgr;
	player.init(r, *res);
}

void GameScene::handleEvent(const SDL_Event& event)
{
    if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)
    {
        goBack = true;
    }
    player.handleEvent(event);
}

Scene* GameScene::update()
{
    player.update();
    if (goBack) {
        auto* home = new HomeScene();
        home->init(renderer, resMgr);
        return home;                   // 返回首页
    }
    return this;
}

void GameScene::render(SDL_Renderer* renderer)
{
    SDL_RenderClear(renderer);

    player.draw(renderer);          // ← 在这里，背景之后

    SDL_RenderPresent(renderer);
}
