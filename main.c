#include "common.h"

#undef main

int main(void)
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG);

    SDL_Window *window = SDL_CreateWindow("Mayi",WINDOW_LOCATION_X , WINDOW_LOCATION_Y, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *GlobalRenderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    InterfaceInit(window, GlobalRenderer);
    SDL_Event EventStart;
    bool IsStart = false;
    while (1)
    {
        while (SDL_PollEvent(&EventStart))
        {
            switch (EventStart.type)
            {
            case SDL_QUIT:
                SDL_DestroyWindow(window);
                SDL_DestroyRenderer(GlobalRenderer);
                IMG_Quit();
                SDL_Quit();
                return 0;
            case SDL_KEYDOWN:
                if (EventStart.key.keysym.sym == SDLK_SPACE)
                {
                    IsStart = true;
                }
                break;
            default:
                break;
            }
        }
        SDL_Delay(5);
        if (IsStart)break;
    }
    SDL_SetRenderDrawColor(GlobalRenderer, 0, 0, 0, 0xFF);
    SDL_RenderClear(GlobalRenderer);
    SDL_RenderPresent(GlobalRenderer);
    Room *InitialRoom = CreateBeginningRoom();
    LoadSquares(InitialRoom,GlobalRenderer);
    LoadEntities(InitialRoom,GlobalRenderer);
    SDL_Event op;
    while (1)
    {
        while (SDL_PollEvent(&op))
        {
            switch (op.type)
            {
            case SDL_QUIT:
                SDL_DestroyWindow(window);
                SDL_DestroyRenderer(GlobalRenderer);
                IMG_Quit();
                SDL_Quit();
                return 0;
            default:
                break;
            }
        }
        SDL_Delay(5);
    }

    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(GlobalRenderer);
    IMG_Quit();
    SDL_Quit();
    return 0;
}