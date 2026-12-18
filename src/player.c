#include "player.h"
#include "common.h"
#include <math.h>

int CardDamage;
int CardMoveSpeed;


void CreatePlayer()
{
    switch (PlayerType)
    {
    case 0:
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
        player->ShootSpeed = 15;
        player->ShootDelay = 15;
        player->ShootRange = 30;
        player->BuffetType = CommonBuffetFriendly;
        player->hp_max = 6;
        player->hp = 6;
        player->DamageValue = 1;
        player->Money = 0;
        player->BombNumber = 0;
        player->BombDelay = 30;
        player->KeyNumber = 0;
        player->IsInvincible = false;
        player->props.head = NULL;
        player->props.tail = NULL;
        player->PlayerProp = NULL;
        player->PlayerTrinket = NULL;
        player->PlayerCard = NULL;
        player->surface = AssetLoadSurface("./external/image/Mayi_left.png");
        player->surfaceL = AssetLoadSurface("./external/image/Mayi_left.png");
        player->surfaceR = AssetLoadSurface("./external/image/Mayi_right.png");
        break;
    case 1:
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
        player->MoveSpeedLimit = 8;
        player->ShootVector = C;
        player->ShootSpeed = 15;
        player->ShootDelay = 15;
        player->ShootRange = 30;
        player->BuffetType = CommonBuffetFriendly;
        player->hp_max = 10;
        player->hp = 10;
        player->DamageValue = 1;
        player->Money = 0;
        player->BombNumber = 0;
        player->BombDelay = 30;
        player->KeyNumber = 0;
        player->IsInvincible = false;
        player->props.head = NULL;
        player->props.tail = NULL;
        player->PlayerProp = NULL;
        player->PlayerTrinket = NULL;
        player->PlayerCard = NULL;
        player->surface = AssetLoadSurface("./external/image/Niu_left.png");
        player->surfaceL = AssetLoadSurface("./external/image/Niu_left.png");
        player->surfaceR = AssetLoadSurface("./external/image/Niu_right.png");
        break;
    case 2:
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
        player->CanFly = true;
        player->ShootVector = C;
        player->ShootSpeed = 10;
        player->ShootDelay = 10;
        player->ShootRange = 30;
        player->BuffetType = CommonBuffetFriendly;
        player->hp_max = 4;
        player->hp = 4;
        player->DamageValue = 1;
        player->Money = 0;
        player->BombNumber = 0;
        player->BombDelay = 30;
        player->KeyNumber = 0;
        player->IsInvincible = false;
        player->props.head = NULL;
        player->props.tail = NULL;
        player->PlayerProp = NULL;
        player->PlayerTrinket = NULL;
        player->PlayerCard = NULL;
        player->surface = AssetLoadSurface("./external/image/ShuiLong_left.png");
        player->surfaceL = AssetLoadSurface("./external/image/ShuiLong_left.png");
        player->surfaceR = AssetLoadSurface("./external/image/ShuiLong_right.png");
        break;
    default:
        break;
    }
}


void FreePlayer()
{
    if (player == NULL)return;
    FreeEntity(&player->props);
    if (player->PlayerTrinket != NULL)free(player->PlayerTrinket);
    if (player->PlayerCard != NULL)free(player->PlayerCard);
    free(player);
    player = NULL;
}

void ToMovePlayer()
{
    const Uint8* keyState = SDL_GetKeyboardState(NULL);
    int input_x = (keyState[SDL_SCANCODE_D] ? 1 : 0) - (keyState[SDL_SCANCODE_A] ? 1 : 0);
    int input_y = (keyState[SDL_SCANCODE_S] ? 1 : 0) - (keyState[SDL_SCANCODE_W] ? 1 : 0);

    player->ax = input_x;
    player->ay = input_y;

    if (input_x < 0)
    {
        player->surface = player->surfaceL;
        player->facing = L;
    }
    else if (input_x > 0)
    {
        player->surface = player->surfaceR;
        player->facing = R;
    }
    else if (input_y < 0)
    {
        player->facing = U;
    }
    else if (input_y > 0)
    {
        player->facing = D;
    }
}

void DoPlayer()
{
    if (player->ShootDelay>0)player->ShootDelay--;
    if (player->BombDelay>0)player->BombDelay--;

    SDL_PumpEvents();
    ToMovePlayer();
    if (!player->ShootDelay)
    {
        ShootPlayer();
    }

    while (SDL_PollEvent(&op)){
        if (op.type == SDL_KEYDOWN)
        {
            if (op.key.keysym.sym == SDLK_ESCAPE)
            {
                IsPausedRequested = true;
                return;
            }
            if (op.key.keysym.sym == SDLK_m)
            {
                AudioToggleMute();
                continue;
            }
            if (!player->ShootDelay)
            {
                ShootPlayer();
            }
            if (player->BombNumber > 0 && !player->BombDelay)
            {
                LayBomb();
            }
            if (player->PlayerProp && player->PlayerProp->DelayTime == 0)
            {
                PlayerUseProp();
            }
            if (player->PlayerCard)
            {
                PlayerUseCard();
            }
        }else if (op.type == SDL_QUIT)
        {
            IsRunning = false;
            EndType = 1;
        }
    }
}

void ShootPlayer()
{
    const Uint8* keyState = SDL_GetKeyboardState(NULL);
    if (keyState[SDL_SCANCODE_UP])
    {
        player->ShootVector = U;
        CreateBuffetPlayer();
        player->ShootDelay = player->ShootSpeed;
    }else if (keyState[SDL_SCANCODE_DOWN])
    {
        player->ShootVector = D;
        CreateBuffetPlayer();
        player->ShootDelay = player->ShootSpeed;
    }else if (keyState[SDL_SCANCODE_LEFT])
    {
        player->ShootVector = L;
        CreateBuffetPlayer();
        player->ShootDelay = player->ShootSpeed;
    }else if (keyState[SDL_SCANCODE_RIGHT])
    {
        player->ShootVector = R;
        CreateBuffetPlayer();
        player->ShootDelay = player->ShootSpeed;
    }
}

void LayBomb()
{
    const Uint8* keyState = SDL_GetKeyboardState(NULL);
    if (keyState[SDL_SCANCODE_E])
    {
        player->BombNumber--;
        CreateBomb(CommonBomb);
        player->BombDelay = 30;
    }
}

void UpdatePlayer()
{
    MovePlayer();
    DoPlayerProps();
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
    if (player->PlayerTrinket && player->PlayerTrinket->DetailType == BlindRage)InvincibleTime += 90;
    AudioPlaySfx(SFX_HURT);
}

void PlayerUseProp()
{
    const Uint8* keyState = SDL_GetKeyboardState(NULL);
    if (keyState[SDL_SCANCODE_SPACE])
    {
        Entity *Prop = player->PlayerProp;
        switch (player->PlayerProp->DetailType)
        {
        case YumHeart:
            if (player->hp == player->hp_max)return;
            player->hp += 2;
            IsLimitValue(&player->hp,player->hp_max);
            Prop->DelayTime= Prop->chargeValue;
            break;
        case GuppyPaw:
            if (player->hp_max == 0)return;
            player->hp_max -= 2;
            player->HaveSoulHeart = true;
            player->SoulHeartValue += 6;
            IsLimitValue(&player->hp,player->hp_max);
            break;
        case DeathBook:
            Entity* entity = room->entities.head;
            while (entity!=NULL)
            {
                if (entity->type == monster || entity->type == boss)
                {
                    entity->hp -= 40;
                }
                entity = entity->next;
            }
            Prop->DelayTime= Prop->chargeValue;
            break;
        default:
            break;
        }
    }
}

void DoPlayerProps()
{
    Entity *target = player->props.head;
    while (target != NULL)
    {
        if (target ->DetailType == BrotherBobby)
        {
            double dx = player->x - target->x;
            double dy = player->y - target->y;
            double length = sqrt(dx * dx + dy * dy);
            if (length > 0)
            {
                target->vx = (dx / length) * target->MoveSpeed;
                target->vy = (dy / length) * target->MoveSpeed;
            }
            target->x+=target->vx;
            target->y+=target->vy;
            if (JudgeCrashPlayer(target))
            {
                target->x -= target->vx;
                target->y -= target->vy;
            }
            target->vx = 0;
            target->vy = 0;
            if (length > 200)
            {
                target->x = player->x;
                target->y = player->y;
            }
            Entity* targetMonster = room->entities.head;
            if (target->ShootDelay == 0)
            {
                while (targetMonster != NULL)
                {
                    if (targetMonster->type == monster || targetMonster->type == boss)
                    {
                        if (Distance(targetMonster->x+targetMonster->w/2,targetMonster->y+targetMonster->h/2,target->x+target->w/2,target->y+target->h/2) <= target->DetectRange)
                        {
                            dx = targetMonster->x - target->x;
                            dy = targetMonster->y - target->y;
                            length = sqrt(dx * dx + dy * dy);
                            if (length > 0)
                            {
                                double vx = (dx / length);
                                double vy = (dy / length);
                                CreateBuffetOthers(target, vx, vy);
                                target->ShootDelay = target->ShootSpeed;
                                return;
                            }
                        }
                    }
                    targetMonster = targetMonster->next;
                }
            }else
            {
                target->ShootDelay--;
            }
        }else if (target->DetailType == HaloOfFiles)
        {
            UpdateMonsterSurface(target);
            if (target->MoveDelay>0)
            {
                target->MoveDelay--;
                target = target->next;
                continue;
            }else if (target->MoveDelay == 0)
            {
                target->angle += 20;
                if (target->angle >= 360)target->angle -= 360;
                target->x = player->x+cos(target->angle * M_PI / 180)*target->radius;
                target->y = player->y+sin(target->angle * M_PI / 180)*target->radius;
                target->MoveDelay = target->MoveSpeed;
            }
        }
        target = target->next;
    }
}

void PlayerUseCard()
{
    const Uint8* keyState = SDL_GetKeyboardState(NULL);
    if (keyState[SDL_SCANCODE_Q])
    {
        switch (player->PlayerCard->DetailType)
        {
        case Fool:
            Room* TargetInitialRoom = map->head;
            while (TargetInitialRoom != NULL)
            {
                if (TargetInitialRoom->type == InitialRoom)
                {
                    IsUpdateRoom = true;
                    NextRoom = TargetInitialRoom;
                    player->x = TargetInitialRoom->RoomWidth*SQUARE_SIZE/2;
                    player->y = TargetInitialRoom->RoomHeight*SQUARE_SIZE/2;
                    free(player->PlayerCard);
                    player->PlayerCard = NULL;
                    break;
                }
                TargetInitialRoom = TargetInitialRoom->next;
            }
            break;
        case Emperor:
            Room* TargetBossRoom = map->head;
            while (TargetBossRoom != NULL)
            {
                if (TargetBossRoom->type == BossRoom)
                {
                    IsUpdateRoom = true;
                    NextRoom = TargetBossRoom;
                    Boss = TargetBossRoom->entities.head;
                    player->x = TargetBossRoom->RoomWidth*SQUARE_SIZE/2;
                    player->y = TargetBossRoom->RoomHeight*SQUARE_SIZE/2;
                    player->IsInvincible = true;
                    InvincibleTime = 90;
                    free(player->PlayerCard);
                    player->PlayerCard = NULL;
                    break;
                }
                TargetBossRoom = TargetBossRoom->next;
            }
            break;
        case Empress:
            CardDamage = 2;
            CardMoveSpeed = 1;
            player->DamageValue += CardDamage;
            player->MoveSpeedLimit += CardMoveSpeed;
            free(player->PlayerCard);
            player->PlayerCard = NULL;
            break;
        case Hierophant:
            player->HaveSoulHeart = true;
            player->SoulHeartValue += 4;
            free(player->PlayerCard);
            player->PlayerCard = NULL;
            break;
        case Lovers:
            player->hp_max += 4;
            player->hp += 4;
            IsLimitValue(&player->hp,player->hp_max);
            free(player->PlayerCard);
            player->PlayerCard = NULL;
            break;
        case Justice:
            int temp = rand() % 3;
            if (temp == 0)
            {
                player->hp += 2;
                IsLimitValue(&player->hp,player->hp_max);
            }else if (temp == 1)
            {
                player->HaveSoulHeart = true;
                player->SoulHeartValue += 2;
            }else if (temp == 2)
            {
                player->HaveBlackHeart = true;
                player->BlackHeartValue += 2;
            }
            temp = rand() % 10;
            if (temp < 7)
            {
                player->Money++;
            }else if (temp == 8 || temp == 7)
            {
                player->Money += 2;
            }else if (temp == 9 )
            {
                player->Money += 5;
            }
            player->KeyNumber++;
            player->BombNumber++;
            free(player->PlayerCard);
            player->PlayerCard = NULL;
            break;
        case Cbook:
            snprintf(effectText, sizeof(effectText), "C语言水平 UP UP UP！");
            effectDelay = 120;
            free(player->PlayerCard);
            player->PlayerCard = NULL;
            AudioPlaySfx(SFX_VICTORY);
            if (room != NULL && room->type == EndRoom)
            {
                IsRunning = false;
                EndType = 3;
            }
            break;
        case Pill:
            int PillEffect = rand() % 10;
            switch (PillEffect)
            {
                case 0:
                    player->hp_max += 2;
                    player->hp += 2;
                break;
                case 1:
                    if (player->hp_max > 2)
                    {
                        player->hp_max -= 2;
                        if (player->hp > player->hp_max)player->hp = player->hp_max;
                    }
                break;
                case 2:
                    player->ShootSpeed -= 3;
                    if (player->ShootSpeed < 4)player->ShootSpeed = 4;
                    snprintf(effectText, sizeof(effectText), "药丸：射速提升！");
                    effectDelay = 60;
                break;
                case 3:
                    player->ShootSpeed += 3;
                    if (player->ShootSpeed > 30)player->ShootSpeed = 30;
                    snprintf(effectText, sizeof(effectText), "药丸：射速降低");
                    effectDelay = 60;
                break;
                case 4:
                    player->ShootRange += 10;
                    snprintf(effectText, sizeof(effectText), "药丸：射程提升！");
                    effectDelay = 60;
                break;
                case 5:
                    player->ShootRange -= 10;
                    if (player->ShootRange < 12)player->ShootRange = 12;
                    snprintf(effectText, sizeof(effectText), "药丸：射程降低");
                    effectDelay = 60;
                break;
                case 6:
                    player->MoveSpeedLimit++;
                    if (player->MoveSpeedLimit > 18)player->MoveSpeedLimit = 18;
                    snprintf(effectText, sizeof(effectText), "药丸：移速提升！");
                    effectDelay = 60;
                break;
                case 7:
                    player->MoveSpeedLimit--;
                    if (player->MoveSpeedLimit < 4)player->MoveSpeedLimit = 4;
                    snprintf(effectText, sizeof(effectText), "药丸：移速降低");
                    effectDelay = 60;
                break;
                case 8:
                    player->hp = player->hp_max;
                break;
                case 9:
                    player->HaveBlackHeart = true;
                    player->BlackHeartValue += 2;
                break;
            }
            free(player->PlayerCard);
            player->PlayerCard = NULL;
            break;
        default:
            break;
        }
    }
}