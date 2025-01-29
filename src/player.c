#include "player.h"
#include "common.h"

extern SDL_Event op;
extern bool IsRunning;
extern Room* room;
extern Player* player;
extern int InvincibleTime;


void CreatePlayer()
{
    player->attr = friendly;
    player->x = 7*SQUARE_SIZE;
    player->y = 5*SQUARE_SIZE;
    player->w = SQUARE_SIZE;
    player->h = SQUARE_SIZE;
    player->vx = 0;
    player->vy = 0;
    player->ax = 0;
    player->ay = 0;
    player->facing = C;
    player->MoveSpeedLimit = 10;
    player->ShootVector = C;
    player->ShootSpeed = 10;
    player->ShootDelay = 10;
    player->hp_max = 6;
    player->hp = 6;
    player->DamageValue = 100;
    player->Money = 10;
    player->BombNumber = 10;
    player->BombDelay = 30;
    player->KeyNumber = 2;
    player->IsInvincible = false;
    player->surface = IMG_Load("./external/image/Mayi_left.png");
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
    if (player->BombDelay>0)player->BombDelay--;
    while (SDL_PollEvent(&op)){
        if (op.type == SDL_KEYDOWN)
        {
            ToMovePlayer();
            if (!player->ShootDelay)
            {
                ShootPlayer();
                player->ShootDelay = player->ShootSpeed;
            }
            if (player->BombNumber > 0 && !player->BombDelay)
            {
                LayBomb();
                player->BombDelay = 30;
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
        CreateBuffetPlayer(CommonBuffetFriendly);
    }else if (keyState[SDL_SCANCODE_DOWN])
    {
        player->ShootVector = D;
        CreateBuffetPlayer(CommonBuffetFriendly);
    }else if (keyState[SDL_SCANCODE_LEFT])
    {
        player->ShootVector = L;
        CreateBuffetPlayer(CommonBuffetFriendly);
    }else if (keyState[SDL_SCANCODE_RIGHT])
    {
        player->ShootVector = R;
        CreateBuffetPlayer(CommonBuffetFriendly);
    }
}

void LayBomb()
{
    const Uint8* keyState = SDL_GetKeyboardState(NULL);
    if (keyState[SDL_SCANCODE_E])
    {
        player->BombNumber--;
        CreateBomb(CommonBomb);
    }
}

void UpdatePlayer()
{
    MovePlayer();
}

void PlayerHurt(int DamageValue)
{
    if (player->HaveBlackHeart)
    {
        player->BlackHeartValue -= DamageValue;
        if (player->BlackHeartValue <= 0)
        {
            player->HaveBlackHeart = false;
            player->BlackHeartValue = 0;
            BlackHeartBlast();
        }
    }else if(player->HaveSoulHeart)
    {
        player->SoulHeartValue -= DamageValue;
        if (player->SoulHeartValue <= 0)
        {
            player->HaveSoulHeart = false;
            player->SoulHeartValue = 0;
        }
    }else
    {
        player->hp -= DamageValue;
    }
    player->IsInvincible = true;
    InvincibleTime = 90;
    if (player->hp <= 0 && !player->HaveSoulHeart && !player->HaveBlackHeart)
    {
        IsRunning = false;
    }
}