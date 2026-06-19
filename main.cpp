#pragma execution_character_set("utf-8")
#include<SDL.h>
#include<iostream>

using namespace std;


int main(int argc, char* argv[])
{
	SDL_Init(SDL_INIT_VIDEO);

	SDL_Window* window = SDL_CreateWindow(
		"´°¿Ú",
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		800, 
		600,
		SDL_WINDOW_SHOWN 
	);

	while (1) {

	}

	return 0;
}