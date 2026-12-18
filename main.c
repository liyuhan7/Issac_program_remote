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
    if (!HasCustomSeed)
    {
        RunSeed = (unsigned int)time(NULL) ^ (SDL_GetTicks() * 2654435761u);
    }
    srand(RunSeed);
    RunStartTicks = SDL_GetTicks();
    IsPausedRequested = false;

    player = calloc(1, sizeof(Player));
    map = NULL;
    room = NULL;
    Boss = NULL;

    CreatePlayer();
    CreateMap1();
    CreateMap2();
    CreateMap3();
    CreateMap4();

    ComputeMapGridCoordinates(map1);
    ComputeMapGridCoordinates(map2);
    ComputeMapGridCoordinates(map3);
    ComputeMapGridCoordinates(map4);

    map = map1;
    room = map->head;
    if (room != NULL)
    {
        room->IsVisited = true;
    }
    AudioUpdateBgm(false);
}

static void CleanupGameSession(void)
{
    FreeMap(map1);
    FreeMap(map2);
    FreeMap(map3);
    FreeMap(map4);
    map1 = NULL;
    map2 = NULL;
    map3 = NULL;
    map4 = NULL;
    map = NULL;
    room = NULL;
    NextRoom = NULL;
    NextMap = NULL;
    Boss = NULL;
    FreePlayer();
    player = NULL;
}

int main(int argc, char* argv[])
{
    Uint32 frame_start;

    for (int i = 1; i < argc - 1; i++)
    {
        if (strcmp(argv[i], "--seed") == 0)
        {
            RunSeed = (unsigned int)strtoul(argv[i + 1], NULL, 16);
            HasCustomSeed = true;
            break;
        }
    }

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
        if (IsPausedRequested)
        {
            IsPausedRequested = false;
            LoadSquares();
            LoadEntities();
            LoadPlayer();
            DrawGameHud();
            int pause_action = RunPauseMenu();
            if (pause_action == 1)
            {
                CleanupGameSession();
                goto Start;
            }
            if (pause_action == 2)
            {
                IsRunning = false;
                EndType = 1;
                break;
            }
            continue;
        }
        UpdatePlayer();
        DoEntity();
        DetectRoom();
        AudioUpdateBgm(Boss != NULL);
        LoadSquares();
        LoadEntities();
        LoadPlayer();
        DrawGameHud();
        SDL_RenderPresent(renderer);

        DelayFrame(frame_start);
        UpdateRoom();
        UpdateMap();
    }

    if (EndType == 2 || EndType == 3)
    {
        if (EndType == 2)
        {
            DrawDeathInterface();
        }
        else
        {
            DrawVictoryInterface();
        }
        bool is_select = false;

        while (!is_select)
        {
            frame_start = SDL_GetTicks();
            while (SDL_PollEvent(&op))
            {
                switch (op.type)
                {
                case SDL_QUIT:
                    is_select = true;
                    break;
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

    CleanupGameSession();
    CloseScreen();
    return 0;
}