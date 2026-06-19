using namespace std;
#include "TextButton.h"

TextButton::TextButton()
{
}

TextButton::~TextButton()
{
	Destroy();
}

int TextButton::Creat(const TextButtonCfg& Cfg, SDL_Renderer* renderer)
{
	Destroy();

	tbc = Cfg;

	if (!tbc.font) return 0;

	//TTF渲染文字，表面，纹理
	SDL_Surface* surface = TTF_RenderUTF8_Blended(
		tbc.font.get(),
		tbc.text.c_str(),
		tbc.textColor
	);

	if (!tbc.font) return 0;

	texture = SDL_CreateTextureFromSurface(renderer, surface);
	//纹理已创建，表面可以释放
	SDL_FreeSurface(surface);

	return texture != nullptr;
}

void TextButton::Destroy()
{
	if (texture) {
		SDL_DestroyTexture(texture);
		texture = nullptr;
	}
}

void TextButton::Draw(SDL_Renderer* renderer) const
{
	SDL_RenderCopy(renderer, texture, NULL, &tbc.rect);
}


