#include "player.h"
#include "common.h"

extern SDL_Event op;
extern bool IsRunning;
extern Room* room;
extern Player* player;

bool JudgeLocationValidPlayer()
{
    return player->x>=1*SQUARE_SIZE && player->x<=(room->RoomWidth-1)*SQUARE_SIZE-player->w && player->y>=1*SQUARE_SIZE && player->y<=(room->RoomHeight-1)*SQUARE_SIZE-player->h;
    //TODO
}

void ToMovePlayer()
{
    const Uint8* keyState = SDL_GetKeyboardState(NULL);
    if (keyState[SDL_SCANCODE_W])
    {
        player->facing = U;
        player->ay = -ACC_SPEED_START;
    }
    if (keyState[SDL_SCANCODE_S])
    {
        player->facing = D;
        player->ay = ACC_SPEED_START;
    }
    if (keyState[SDL_SCANCODE_D])
    {
        player->facing = R;
        player->surface = IMG_Load("./external/image/Mayi_right.png");
        player->ax = ACC_SPEED_START;
    }
    if (keyState[SDL_SCANCODE_A])
    {
        player->facing = L;
        player->surface = IMG_Load("./external/image/Mayi_left.png");
        player->ax = -ACC_SPEED_START;
    }
}

void DoPlayer()
{
    if (player->ShootDelay>0)player->ShootDelay--;
    while (SDL_PollEvent(&op)){
        if (op.type == SDL_KEYDOWN)
        {
            ToMovePlayer(player);
            if (!player->ShootDelay)
            {
                ShootPlayer(player);
                player->ShootDelay = player->ShootSpeed;
            }
        }else if (op.type == SDL_QUIT)
        {
            IsRunning = false;
        }
    }
}

void ShootPlayer()
{
    const Uint8* keyState = SDL_GetKeyboardState(NULL);
    if (keyState[SDL_SCANCODE_UP])
    {
        player->ShootVector = U;
        CreateBulletPlayer();
    }else if (keyState[SDL_SCANCODE_DOWN])
    {
        player->ShootVector = D;
        CreateBulletPlayer();
    }else if (keyState[SDL_SCANCODE_LEFT])
    {
        player->ShootVector = L;
        CreateBulletPlayer();
    }else if (keyState[SDL_SCANCODE_RIGHT])
    {
        player->ShootVector = R;
        CreateBulletPlayer();
    }
}
void UpdatePlayer()
{
    MovePlayer();
}