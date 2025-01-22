//
// Created by 24125 on 25-1-11.
//
#include "common.h"
extern SDL_Window *window;
extern SDL_Renderer *renderer;


int InterfaceInit()
{

    BackgroundInit(window, renderer);
    DrawInterfaceMayi(renderer);
    DrawTittle(window,renderer);
    DrawHintText(window,renderer);
    return 0;
}

void BackgroundInit()
{
    SDL_SetRenderDrawColor(renderer, 0xC3, 0x9B, 0x71, 0xFF);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
}

