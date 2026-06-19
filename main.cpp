#pragma execution_character_set("utf-8")
#include<SDL.h>
#include<SDL_image.h>
#include<SDL_ttf.h>
#include<iostream>
#include"Game.h"

using namespace std;




int main(int argc, char* argv[])
{
	//初始化窗口
	SDL_Init(SDL_INIT_VIDEO);
	// 初始化 SDL_image，支持 JPG 格式
	IMG_Init(IMG_INIT_JPG);
	//初始化ttf，可文字渲染
	TTF_Init();

	SDL_Window* window = SDL_CreateWindow(
		"窗口",	//窗口名
		SDL_WINDOWPOS_CENTERED,	//窗口左上角：居中
		SDL_WINDOWPOS_CENTERED,	//窗口右上角：居中
		1080,	//窗口宽度
		720,	//窗口高度
		SDL_WINDOW_SHOWN	//窗口创建标志位：创建完成后直接显示窗口
	);

	//创建渲染器
	SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

	//加载背景图片为纹理
	SDL_Texture* bgTexture = IMG_LoadTexture(renderer, "res/image/background/bg1.jpg");
	if (!bgTexture) {
		cout << "加载图片失败" << IMG_GetError() << endl;
	}

	SDL_Event event;
	bool running = true;
	while (running) {
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT) {
				running = false;
			}
		}

		//清屏
		SDL_RenderClear(renderer);
		//绘制
		SDL_Rect dstRect = { 0,0,1080,720 };
		SDL_RenderCopy(renderer, bgTexture, NULL, &dstRect);
		//显示
		SDL_RenderPresent(renderer);
	}




	SDL_DestroyTexture(bgTexture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	IMG_Quit();
	SDL_Quit();

	return 0;
}