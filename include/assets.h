#ifndef ASSETS_H
#define ASSETS_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

void AssetsInit(void);
void AssetsQuit(void);

SDL_Surface* AssetLoadSurface(const char* path);
SDL_Texture* AssetGetTexture(SDL_Surface* surface);
SDL_Texture* AssetLoadTexture(const char* path);
TTF_Font* AssetGetFont(int pt_size);
SDL_Surface* AssetRenderOutlinedText(const char* text, int pt_size, SDL_Color color, SDL_Color outline_color, int outline_px);

void AssetDrawText(const char* text, int pt_size, SDL_Color color, SDL_Rect dst);
void AssetDrawTextAligned(const char* text, int pt_size, SDL_Color color, int x, int y, int max_w, int h, int align);

#endif // ASSETS_H
