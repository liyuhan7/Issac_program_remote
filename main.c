#include "common.h"

#undef main

static void DelayFrame(Uint32 frame_start)
{
    Uint32 frame_time = SDL_GetTicks() - frame_start;
    if (frame_time < FRAME_DELAY)
    {
        SDL_Delay(FRAME_DELAY - frame_time);
    }
}

static int RunStartScreen(void)
{
    bool is_start = false;

    while (!is_start)
    {
        Uint32 frame_start = SDL_GetTicks();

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

        DelayFrame(frame_start);
    }

    return 1;
}

static int RunPlayerSelection(void)
{
    bool is_select_finished = false;

    DrawPlayerSelect();
    while (!is_select_finished)
    {
        Uint32 frame_start = SDL_GetTicks();

        switch (SelectPlayer())
        {
        case 0:
            return 0;
        case 1:
            is_select_finished = true;
            break;
        default:
            break;
        }

        if (SelectDelay > 0)
        {
            SelectDelay--;
        }

        DelayFrame(frame_start);
    }

    return 1;
}

static void PrepareGameSession(void)
{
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
}

static void CleanupGameSession(void)
{
    FreeMap(map1);
    FreeMap(map2);
    FreeMap(map3);
    FreePlayer();
}

int main(void)
{
    Uint32 frame_start;

    InitScreen();
    InterfaceInit();
    srand(time(NULL));

    if (RunStartScreen() == 0)
    {
        return 0;
    }

Start:
    LoadDelay();

    if (RunPlayerSelection() == 0)
    {
        return 0;
    }

    PrepareGameSession();
    LoadDelay();
    IsRunning = true;
    while (IsRunning)
    {
        frame_start = SDL_GetTicks();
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

        DelayFrame(frame_start);
        UpdateRoom();
        UpdateMap();
    }

    switch (EndType)
    {
    case 1:
        break;
    case 2:
        DrawDeathInterface();
        {
            bool is_select = false;

            while (!is_select)
            {
                while (SDL_PollEvent(&op))
                {
                    switch (op.type)
                    {
                    case SDL_QUIT:
                        is_select = true;
                    case SDL_KEYDOWN:
                        if (op.key.keysym.sym == SDLK_SPACE)
                        {
                            CleanupGameSession();
                            goto Start;
                        }
                        else if (op.key.keysym.sym == SDLK_ESCAPE)
                        {
                            is_select = true;
                        }
                        break;
                    default:
                        break;
                    }
                }

                DelayFrame(frame_start);
            }
        }
    default:
        break;
    }

    CleanupGameSession();
    CloseScreen();
    return 0;
}