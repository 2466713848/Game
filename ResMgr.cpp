#include "ResMgr.h"
#include <iostream>

void ResMgr::setRenderer(SDL_Renderer* r) {
    renderer = r;
}

// 图片
SDL_Texture* ResMgr::loadTexture(const string& key, const char* path) {
    if (textures.count(key)) return textures[key];

    SDL_Texture* tex = IMG_LoadTexture(renderer, path);
    if (!tex)
        cout << "纹理加载失败 [" << key << "]: " << IMG_GetError() << endl;

    textures[key] = tex;
    return tex;
}

SDL_Texture* ResMgr::getTexture(const string& key) {
    return textures.count(key) ? textures[key] : nullptr;
}

TTF_Font* ResMgr::loadFont(const string& key, const char* path, int size) {
    if (fonts.count(key)) return fonts[key];

    TTF_Font* f = TTF_OpenFont(path, size);
    if (!f)
        cout << "字体加载失败 [" << key << "]: " << TTF_GetError() << endl;

    fonts[key] = f;
    return f;
}

TTF_Font* ResMgr::getFont(const string& key) {
    return fonts.count(key) ? fonts[key] : nullptr;
}

SDL_Texture* ResMgr::loadText(const string& key, const string& fontKey,
    const string& text, SDL_Color color) {
    TTF_Font* f = getFont(fontKey);
    if (!f) return nullptr;

    if (textures.count(key)) {
        SDL_DestroyTexture(textures[key]);
    }

    SDL_Surface* s = TTF_RenderUTF8_Blended(f, text.c_str(), color);
    if (!s) return nullptr;

    textures[key] = SDL_CreateTextureFromSurface(renderer, s);
    SDL_FreeSurface(s);
    return textures[key];
}

ResMgr::ResMgr()
{
}

ResMgr::~ResMgr() {
    for (auto& p : textures)
        if (p.second) SDL_DestroyTexture(p.second);
    for (auto& p : fonts)
        if (p.second) TTF_CloseFont(p.second);
}
