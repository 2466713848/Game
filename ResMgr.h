#pragma once

#include<SDL.h>
#include<map>
#include<string>
#include<SDL_image.h>
#include<iostream>
#include<SDL_ttf.h>

using namespace std;

class ResMgr {
public:
    ResMgr();
    ~ResMgr();

    void setRenderer(SDL_Renderer* r);

    // 图片
    SDL_Texture* loadTexture(const string& key, const char* path);
    SDL_Texture* getTexture(const string& key);

    //字体
    TTF_Font* loadFont(const string& key, const char* path, int size);
    TTF_Font* getFont(const string& key);

    //文字纹理
    SDL_Texture* loadText(const string& key, const string& fontKey,
        const string& text, SDL_Color color);


private:
    SDL_Renderer* renderer = nullptr;
    map<string, SDL_Texture*> textures;
    map<string, TTF_Font*>    fonts;
};
