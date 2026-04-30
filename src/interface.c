//
// Created by 24125 on 25-1-11.
//
#include "common.h"

int SelectDelay;

int InterfaceInit(void)
{
    BackgroundInit();
    DrawInterfaceMayi(renderer);
    DrawTittle(window, renderer);
    DrawHintText(window, renderer);
    return 0;
}

void BackgroundInit(void)
{
    SDL_SetRenderDrawColor(renderer, 0xC3, 0x9B, 0x71, 0xFF);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
}

int SelectPlayer(void)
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
            else if (op.key.keysym.sym == SDLK_LEFT && SelectDelay == 0)
            {
                PlayerType--;
                if (PlayerType < 0)
                {
                    PlayerType += 3;
                }
                DrawPlayerSelect();
                SelectDelay = 30;
            }
            else if (op.key.keysym.sym == SDLK_RIGHT && SelectDelay == 0)
            {
                PlayerType++;
                if (PlayerType > 2)
                {
                    PlayerType -= 3;
                }
                DrawPlayerSelect();
                SelectDelay = 30;
            }
            return -1;
        default:
            break;
        }
    }
    return -1;
}