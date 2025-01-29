#include "common.h"

#undef main

extern bool IsRunning;
extern Room* room;
extern SDL_Event op;
extern SDL_Window* window;
extern SDL_Renderer* renderer;
extern Player* player;
extern Map* map;
extern bool IsUpdateRoom;
extern Room* NextRoom;
extern Map* NextMap;
extern bool IsUpdateMap;
extern Map* map1;
extern Map* map2;
extern Map* map3;

int main(void)
{
    InitScreen();
    InterfaceInit();
    srand(time(NULL));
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
    CreatePlayer();
    CreateMap1();
    CreateMap2();
    CreateMap3();
    map = map1;
    room = map->head;
    while (IsRunning)
    {
        frameStart = SDL_GetTicks();
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0xFF);
        SDL_RenderClear(renderer);
        DoPlayer();
        UpdatePlayer();
        DoEntity();
        DetectRoom();
        LoadSquares();
        LoadPlayer();
        LoadEntities();
        SDL_RenderPresent(renderer);
        frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frameTime);
        }
        if (IsUpdateRoom)
        {
            UpdateRoom();
            IsUpdateRoom = false;
        }
        if (IsUpdateMap)
        {
            if (NextMap == NULL)break;
            UpdateMap();
            IsUpdateMap = false;
        }
    }
    FreeMap(map1);
    FreeMap(map2);
    FreeMap(map3);
    free(player);
    CloseScreen();
    return 0;
}