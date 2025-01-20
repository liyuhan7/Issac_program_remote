#include "common.h"

#undef main

extern bool IsRunning;
extern Room* room;
extern SDL_Event op;
extern SDL_Window* window;
extern SDL_Renderer* renderer;
extern Player* player;

int main(void)
{
    InitScreen();
    InterfaceInit();
    Uint32 frameStart, frameTime;
    bool is_start = false;
    while (!is_start)
    {
        frameStart = SDL_GetTicks();
        switch (IsStart())
        {
            case 0:
                return 0;
            case 1:
                is_start = true;
                break;
            default:
                break;
        }
        frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frameTime);
        }
    }
    player = calloc(1, sizeof(Player));
    CreateMap1();
    while (IsRunning)
    {
        frameStart = SDL_GetTicks();
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0xFF);
        SDL_RenderClear(renderer);
        DoPlayer();
        UpdatePlayer();
        DoEntity();
        DetectEntity();
        LoadSquares();
        LoadPlayer();
        LoadEntities();
        SDL_RenderPresent(renderer);
        frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frameTime);
        }
    }
    //TO DO free room and entity
    FreeRoom(room);
    free(player);
    CloseScreen();
    return 0;
}