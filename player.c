#include "player.h"

Entity* InitPlayer()
{
    return CreateEntity(player);
}

bool JudgeLocationValid(Room* room,Entity* player)
{
    return player->x>=1*SQUARE_SIZE && player->x<=(room->RoomWidth-2)*SQUARE_SIZE && player->y>=1*SQUARE_SIZE && player->y<=(room->RoomHeight-2)*SQUARE_SIZE;
    //TODO
}

void MovePlayer(Room* room,Entity* player,int dx, int dy)
{
    player->x += dx;
    player->y += dy;
    if (!JudgeLocationValid(room,player))
    {
        player->x -= dx;
        player->y -= dy;
    }
}

void DoPlayer(Room* room,Entity* player,SDL_Event* op,Uint32* DeltaTime,bool* IsRunning)
{
    int MoveDelay = MAX(0, player->MoveSpeed - *DeltaTime);
    if (MoveDelay == 0)
    {
        *DeltaTime = 0;
        while (SDL_PollEvent(op)){
            if (op->type == SDL_KEYDOWN)
            {
                SDL_Scancode scancode = op->key.keysym.scancode;
                if (scancode == SDL_SCANCODE_W)
                {
                    MovePlayer(room,player,0,-10);
                }
                if (scancode == SDL_SCANCODE_S)
                {
                    MovePlayer(room,player,0,10);
                }
                if (scancode == SDL_SCANCODE_D)
                {
                    player->surface = IMG_Load("./external/image/Mayi_right.png");
                    MovePlayer(room,player,10,0);
                }
                if (scancode == SDL_SCANCODE_A)
                {
                    player->surface = IMG_Load("./external/image/Mayi_left.png");
                    MovePlayer(room,player,-10,0);
                }
            }else if (op->type == SDL_QUIT)
            {
                *IsRunning = false;
            }
        }
    }
}
