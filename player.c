#include "player.h"

extern SDL_Event op;
extern bool IsRunning;


Entity* InitPlayer(Room* room)
{
    return CreateEntity(player,room);
}

bool JudgeLocationValid(Room* room,Entity* player)
{
    return player->x>=1*SQUARE_SIZE && player->x<=(room->RoomWidth-1)*SQUARE_SIZE-player->w && player->y>=1*SQUARE_SIZE && player->y<=(room->RoomHeight-1)*SQUARE_SIZE-player->h;
    //TODO
}

void MovePlayer(Room* room,Entity* player)
{
    const Uint8* keyState = SDL_GetKeyboardState(NULL);
    if (keyState[SDL_SCANCODE_W])
    {
        player->facing = U;
        player->y -= player->MoveDistance;
        if (!JudgeLocationValid(room,player))player->y += player->MoveDistance;
    }
    if (keyState[SDL_SCANCODE_S])
    {
        player->facing = D;
        player->y += player->MoveDistance;
        if (!JudgeLocationValid(room,player))player->y += player->MoveDistance;
    }
    if (keyState[SDL_SCANCODE_D])
    {
        player->facing = R;
        player->surface = IMG_Load("./external/image/Mayi_right.png");
        player->x += player->MoveDistance;
        if (!JudgeLocationValid(room,player))player->x -= player->MoveDistance;
    }
    if (keyState[SDL_SCANCODE_A])
    {
        player->facing = L;
        player->surface = IMG_Load("./external/image/Mayi_left.png");
        player->x -= player->MoveDistance;
        if (!JudgeLocationValid(room,player))player->x += player->MoveDistance;
    }
}

void DoPlayer(Room* room,Entity* player)
{
    if (player->MoveDelay>0)player->MoveDelay--;
    if (player->ShootDelay>0)player->ShootDelay--;
    while (SDL_PollEvent(&op)){
        if (op.type == SDL_KEYDOWN)
        {
            if (!player->MoveDelay)
            {
                MovePlayer(room,player);
                player->MoveDelay = player->MoveSpeed;
            }
            if (!player->ShootDelay)
            {
                ShootPlayer(room,player);
                player->ShootDelay = player->ShootSpeed;
            }
        }else if (op.type == SDL_QUIT)
        {
            IsRunning = false;
        }
    }
}

void ShootPlayer(Room* room,Entity* player)
{
    const Uint8* keyState = SDL_GetKeyboardState(NULL);
    if (keyState[SDL_SCANCODE_UP])
    {
        player->ShootVector = U;
        AppendEntity(&room->entities,CreateEntity(buffet,room));
    }else if (keyState[SDL_SCANCODE_DOWN])
    {
        player->ShootVector = D;
        AppendEntity(&room->entities,CreateEntity(buffet,room));
    }else if (keyState[SDL_SCANCODE_LEFT])
    {
        player->ShootVector = L;
        AppendEntity(&room->entities,CreateEntity(buffet,room));
    }else if (keyState[SDL_SCANCODE_RIGHT])
    {
        player->ShootVector = R;
        AppendEntity(&room->entities,CreateEntity(buffet,room));
    }
}