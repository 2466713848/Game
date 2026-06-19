#pragma once
#include<SDL.h>
#include<SDL_ttf.h>
#include<string>
#include <memory>

using std::shared_ptr;
using std::string;

struct TextButtonCfg {
	string text;
	shared_ptr<TTF_Font> font;
	SDL_Color textColor{ 0,0,0,0 };
	SDL_Rect rect{ 0,0,0,0 };
};

class TextButton {
public:
	TextButton();
	~TextButton();

	//创建按钮纹理
	int Creat(const TextButtonCfg& Cfg, SDL_Renderer* renderer);
	//释放纹理
	void Destroy();
	//绘制
	void Draw(SDL_Renderer* renderer)const;

private:
	SDL_Texture* texture;
	TextButtonCfg tbc;
};