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
    Uint32 frameStart, frameTime;
    while (!IsStart)
    {
        frameStart = SDL_GetTicks();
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
        frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frameTime);
        };
    }
    Room *InitialRoom = CreateBeginningRoom();
    SDL_Event op;
    Uint32 DeltaTime = 0;
    bool running = true;
    while (running)
    {
        frameStart = SDL_GetTicks();
        DeltaTime++;
        SDL_SetRenderDrawColor(GlobalRenderer, 0, 0, 0, 0xFF);
        SDL_RenderClear(GlobalRenderer);
        LoadSquares(InitialRoom,GlobalRenderer);
        LoadEntities(InitialRoom,GlobalRenderer);
        DoPlayer(InitialRoom,InitialRoom->entities.head,&op,&DeltaTime,&running);
        DrawPlayerIcon(GlobalRenderer,InitialRoom->entities.head);
        SDL_RenderPresent(GlobalRenderer);
        frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frameTime);
        }
    }
    //TO DO free room and entity
    FreeRoom(InitialRoom);
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(GlobalRenderer);
    IMG_Quit();
    SDL_Quit();
    return 0;
}