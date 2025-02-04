#include "common.h"

#undef main

extern bool IsRunning;
extern Room* room;
extern SDL_Event op;
extern SDL_Renderer* renderer;
extern Player* player;
extern Map* map;
extern Room* NextRoom;
extern Map* NextMap;
extern Map* map1;
extern Map* map2;
extern Map* map3;
extern Map* map4;
extern int EndType;
extern int SelectDelay;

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
Start:
    LoadDelay();
    bool IsSelectFinnish = false;
    DrawPlayerSelect();
    while (!IsSelectFinnish)
    {
        frameStart = SDL_GetTicks();
        switch (SelectPlayer())
        {
        case 0:
            return 0;
        case 1:
            IsSelectFinnish = true;
        default:
            break;
        }
        if (SelectDelay>0)SelectDelay--;
        frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frameTime);
        }
    }
    player = calloc(1, sizeof(Player));
    map = NULL;
    room = NULL;
    CreatePlayer();
    CreateMap1();
    CreateMap2();
    CreateMap3();
    CreateMap4();
    map = map1;
    room = map->head;
    LoadDelay();
    IsRunning = true;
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
        LoadEntities();
        LoadPlayer();
        SDL_RenderPresent(renderer);
        frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frameTime);
        }
        UpdateRoom();
        UpdateMap();
    }
    switch (EndType)
    {
    case 1:
        break;
    case 2:
        DrawDeathInterface();
        bool IsSelect = false;
        while (!IsSelect)
        {
            while (SDL_PollEvent(&op))
            {
                switch (op.type)
                {
                case SDL_QUIT:
                    IsSelect = true;
                case SDL_KEYDOWN:
                    if (op.key.keysym.sym == SDLK_SPACE)
                    {
                        FreeMap(map1);
                        FreeMap(map2);
                        FreeMap(map3);
                        FreePlayer();
                        goto Start;
                    }else if (op.key.keysym.sym == SDLK_ESCAPE)
                    {
                        IsSelect = true;
                    }
                    break;
                default:
                    break;
                }
            }
            frameTime = SDL_GetTicks() - frameStart;
            if (frameTime < FRAME_DELAY) {
                SDL_Delay(FRAME_DELAY - frameTime);
            }
        }
    default:
        break;
    }
    FreeMap(map1);
    FreeMap(map2);
    FreeMap(map3);
    FreePlayer();
    CloseScreen();
    return 0;
}