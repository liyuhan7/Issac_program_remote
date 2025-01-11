#include "map.h"

int Interface_Init()
{
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG);

    SDL_Window *window = SDL_CreateWindow("Map",INTERFACE_LOCATION_X , INTERFACE_LOCATION_Y, INTERFACE_WIDTH, INTERFACE_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_SetRenderDrawColor(renderer, 0xC3, 0x9B, 0x71, 0xFF);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
    SDL_Surface *surface_Isaac =  IMG_Load("./external/image/Isaac.png");
    SDL_Texture *texture_Isaac = SDL_CreateTextureFromSurface(renderer, surface_Isaac);
    SDL_Rect rect_Isaac = {.x=380, .y=220, .w=200, .h=200};
    SDL_RenderCopy(renderer, texture_Isaac, NULL, &rect_Isaac);
    SDL_RenderPresent(renderer);
    SDL_Delay(2000);

    SDL_DestroyTexture(texture_Isaac);
    SDL_FreeSurface(surface_Isaac);
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    IMG_Quit();
    SDL_Quit();
    return 0;
}