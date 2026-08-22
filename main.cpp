#pragma execution_character_set("utf-8")
#include<SDL.h>
#include<SDL_image.h>
#include<SDL_ttf.h>
#include<iostream>
#include"ResMgr.h"
#include "HomeScene.h"


using namespace std;




int main(int argc, char* argv[])
{
	srand((unsigned)time(nullptr));
	//初始化窗口
	SDL_Init(SDL_INIT_VIDEO);
	// 初始化 SDL_image，支持 png 格式
	IMG_Init(IMG_INIT_PNG);
	//初始化ttf，可文字渲染
	TTF_Init();

	auto window = SDL_CreateWindow(
		"以撒",	//窗口名
		SDL_WINDOWPOS_CENTERED,	//窗口左上角：居中
		SDL_WINDOWPOS_CENTERED,	//窗口右上角：居中
		1280,	//窗口宽度
		720,	//窗口高度
		SDL_WINDOW_SHOWN	//窗口创建标志位：创建完成后直接显示窗口
	);
	auto renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

	ResMgr resMgr;
	resMgr.setRenderer(renderer);

	Scene* current = new HomeScene();
	current->init(renderer, &resMgr);

	int FPS = 60;
	const int frameDelay = 1000 / FPS;
	Uint32 frameStart;
	SDL_Event event;

	while (current) {
		frameStart = SDL_GetTicks();

		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT) {
				delete current;
				current = nullptr;
				break;
			}
			else {
				current->handleEvent(event);
			}
		}

		if (!current) break;

		Scene* next = current->update();
		if (next != current) {
			delete current;
			current = next;
		}

		if (current)
			current->render(renderer);

		int ft = SDL_GetTicks() - frameStart;
		if (ft < frameDelay)
			SDL_Delay(frameDelay - ft);
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	TTF_Quit();
	IMG_Quit();
	SDL_Quit();
	return 0;
}
