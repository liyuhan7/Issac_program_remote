#include "common.h"
#include "interface.h"

#undef main

int main(void)
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG);

    SDL_Window *window = SDL_CreateWindow("Mayi",INTERFACE_LOCATION_X , INTERFACE_LOCATION_Y, INTERFACE_WIDTH, INTERFACE_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *GlobalRenderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Interface_Init(window, GlobalRenderer);
    SDL_Event event;
    while (1)
    {
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
                SDL_DestroyWindow(window);
                SDL_DestroyRenderer(GlobalRenderer);
                IMG_Quit();
                SDL_Quit();
                return 0;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_SPACE)
                {
                    SDL_DestroyWindow(window);
                    SDL_DestroyRenderer(GlobalRenderer);
                    IMG_Quit();
                    SDL_Quit();
                    return 0;
                }
                break;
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