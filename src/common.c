//
// Created by 24125 on 25-1-19.
//
#include "common.h"

#include <math.h>

unsigned long long ID_LIBRARY;
int InvincibleTime;
SDL_Event op;
bool IsRunning = true;
Room* room;
SDL_Window *window;
SDL_Renderer *renderer;
Player* player;
Map* map;
Map* map1;
Map* map2;
Map* map3;
Map* map4;
bool IsUpdateRoom = false;
bool IsUpdateMap = false;
Room* NextRoom;
Map* NextMap;
int EndType;
int PlayerType;
unsigned int RunSeed = 0;
bool HasCustomSeed = false;
Uint32 RunStartTicks = 0;
bool IsPausedRequested = false;

int Distance(int x1, int y1, int x2, int y2)
{
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

void InitScreen(void)
{
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    window = SDL_CreateWindow("蚂蚁的结合 · Isaac", WINDOW_LOCATION_X, WINDOW_LOCATION_Y, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    AssetsInit();
    AudioInit();
}

void CloseScreen(void)
{
    AudioQuit();
    AssetsQuit();
    if (renderer != NULL)
    {
        SDL_DestroyRenderer(renderer);
        renderer = NULL;
    }
    if (window != NULL)
    {
        SDL_DestroyWindow(window);
        window = NULL;
    }
    IMG_Quit();
    SDL_Quit();
}

int IsStart(void)
{
    while (SDL_PollEvent(&op))
    {
        switch (op.type)
        {
        case SDL_QUIT:
            CloseScreen();
            return 0;
        case SDL_KEYDOWN:
            if (op.key.keysym.sym == SDLK_SPACE)
            {
                return 1;
            }
            break;
        default:
            break;
        }
    }
    return -1;
}