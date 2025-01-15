//
// Created by 24125 on 25-1-11.
//
#include "common.h"



int InterfaceInit(SDL_Window *window, SDL_Renderer *renderer)
{

    BackgroundInit(window, renderer);
    DrawInterfaceMayi(renderer);
    DrawTittle(window,renderer);
    DrawHintText(window,renderer);
    return 0;
}

void BackgroundInit(SDL_Window* window, SDL_Renderer* renderer)
{
    SDL_SetRenderDrawColor(renderer, 0xC3, 0x9B, 0x71, 0xFF);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
}

