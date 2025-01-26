//
// Created by 24125 on 25-1-15.
//
#include "common.h"
extern unsigned long long ID_LIBRARY;
extern Room* room;
extern Player* player;
extern bool IsRunning;
extern int InvincibleTime;

bool IsEmptyRoom(EntityList* entities)
{
    return entities->head == NULL;
}

void AppendEntity(EntityList* entities,Entity* entity)
{
    if(IsEmptyRoom(entities))
    {
        entities->head = entity;
        entities->tail = entity;
        entity->next = NULL;
        entity->prev = NULL;
    }else
    {
        entities->tail->next = entity;
        entity->prev = entities->tail;
        entities->tail = entity;
        entity->next = NULL;
    }
}

Entity* QueryEntity(EntityList* entities,unsigned long long targetID)
{
    Entity* target = entities->head;
    while(target != NULL)
    {
        if(target->ID == targetID)return target;
        target = target->next;
    }
    return NULL;
}

void RemoveEntity(EntityList* entities,Entity* entity)
{
    if(IsEmptyRoom(entities) || entity == NULL)return;
    if(entity->type == barrier)
    {
        room->Squares[entity->y/SQUARE_SIZE][entity->x/SQUARE_SIZE].IsReach = true;
    }
    if(entity->prev == NULL)
    {
        entities->head = entity->next;
    }else
    {
        entity->prev->next = entity->next;
    }
    if(entity->next == NULL)
    {
        entities->tail = entity->prev;
    }else
    {
        entity->next->prev = entity->prev;
    }
    free(entity);
}

void FreeEntity(EntityList* entities)
{
    Entity* entity = entities->head;
    while(entity != NULL)
    {
        Entity* temp = entity;
        entity = entity->next;
        SDL_FreeSurface(temp->surface);
        free(temp);
    }
}

void CreateEntities(Room* ROOM,EntityType (*entities)[COMMON_ROOM_WIDTH][2])
{
    for (int i = 0; i < COMMON_ROOM_HEIGHT; i++)
    {
        for (int j = 0; j < COMMON_ROOM_WIDTH; j++)
        {
            CreateEntity(entities[i][j][0],entities[i][j][1],ROOM,j,i);
        }
    }
}

void CreateEntity(EntityType type,int DetailType,Room* ROOM,int x,int y)
{
    switch (type)
    {
    case monster:
        CreateMonster(DetailType,ROOM,x,y);
        break;
    case barrier:
        CreateBarrier(DetailType,ROOM,x,y);
        break;
    case prop:
        CreateProp(DetailType,ROOM,x,y);
        break;
    }
}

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
    player->DamageValue = 1;
    player->Money = 10;
    player->BombNumber = 10;
    player->BombDelay = 30;
    player->KeyNumber = 2;
    player->IsInvincible = false;
    player->surface = IMG_Load("./external/image/Mayi_left.png");
}

void CreateBuffetPlayer(BuffetType buffetType)
{
    switch (buffetType)
    {
        case CommonBuffetFriendly:
            CreateBuffetPlayer1();
            break;
        default:
            break;
    }
}

void CreateBuffetPlayer1()
{
    Entity* Buffet = calloc(1,sizeof(Entity));
    Buffet->type = buffet;
    Buffet->DetailType = CommonBuffetFriendly;
    Buffet->attr = player->attr;
    Buffet->ID = ID_LIBRARY++;
    Buffet->w = SQUARE_SIZE/5;
    Buffet->h = SQUARE_SIZE/5;
    Buffet->MoveSpeedLimit = 10;
    Buffet->MoveWay = Straight;
    switch(player->ShootVector)
    {
    case U:
        Buffet->x = player->x+(player->w-Buffet->w)/2;
        Buffet->y = player->y-Buffet->h;
        Buffet->vy = -Buffet->MoveSpeedLimit;
        break;
    case D:
        Buffet->x = player->x+(player->w-Buffet->w)/2;;
        Buffet->y = player->y+player->h;
        Buffet->vy = Buffet->MoveSpeedLimit;
        break;
    case L:
        Buffet->x = player->x-Buffet->w;;
        Buffet->y = player->y+(player->h-Buffet->h)/2;
        Buffet->vx = -Buffet->MoveSpeedLimit;
        break;
    case R:
        Buffet->x = player->x+player->w;;
        Buffet->y = player->y+(player->w-Buffet->w)/2;
        Buffet->vx = Buffet->MoveSpeedLimit;
        break;
    }
    if (Buffet->vx == 0)Buffet->vx += player->vx;
    if (Buffet->vy == 0)Buffet->vy += player->vy;
    Buffet->facing = player->ShootVector;
    Buffet->IsMoveable = true;
    Buffet->IsTemporary = true;
    Buffet->DelayTime = 40;
    Buffet->CanHurt = true;
    Buffet->DamageValue = player->DamageValue;
    Buffet->surface = IMG_Load("./external/image/buffet.png");
    AppendEntity(&(room->entities),Buffet);
}

void CreateBomb(BombType BombType)
{
    switch (BombType)
    {
        case CommonBomb:
            CreateCommonBomb();
            break;
        default:
            break;
    }
}

void CreateCommonBomb()
{
    Entity* Bomb = (Entity*)calloc(1,sizeof(Entity));
    Bomb->type = BombEntity;
    Bomb->DetailType = CommonBomb;
    Bomb->ID = ID_LIBRARY++;
    Bomb->DelayTime = 60;
    Bomb->x = player->x;
    Bomb->y = player->y;
    Bomb->w = SQUARE_SIZE;
    Bomb->h = SQUARE_SIZE;
    Bomb->DamageValue = 5;
    Bomb->surface = IMG_Load("./external/image/BombEntity.png");
    AppendEntity(&room->entities,Bomb);
}

void BombBlast(Entity* bomb)
{
    if (JudgePlayerInBombRange(bomb) && !player->IsInvincible)
    {
        if (player->HaveBlackHeart)
        {
            player->BlackHeartValue -= 1;
            if (player->BlackHeartValue <= 0)
            {
                player->HaveBlackHeart = false;
                player->BlackHeartValue = 0;
                BlackHeartBlast();
            }
        }else if(player->HaveSoulHeart)
        {
            player->SoulHeartValue -= 1;
            if (player->SoulHeartValue <= 0)
            {
                player->HaveSoulHeart = false;
                player->SoulHeartValue = 0;
            }
        }else
        {
            player->hp -= 1;
        }
        player->IsInvincible = true;
        InvincibleTime = 90;
        if (player->hp <= 0 && !player->HaveSoulHeart && !player->HaveBlackHeart)
        {
            IsRunning = false;
        }
    }
    Entity* target = room->entities.head;
    while (target!=NULL)
    {
        if (JudgeTargetInBombRange(bomb,target))
        {
            if (target->type == monster)
            {
                target->hp -= bomb->DamageValue;
            }else if (target->type == barrier)
            {
                Entity* temp = target;
                target = target->next;
                RemoveEntity(&room->entities,temp);
                continue;
            }
        }
        target = target->next;
    }
    bomb->surface = IMG_Load("./external/image/BombBlast.png");
}

void CreateBarrier(BarrierType type,Room* ROOM,int x, int y)
{
    switch (type)
    {
        case barrier1:
            CreateBarrier1(ROOM,x,y);
            break;
        default:
            break;
    }
}

void CreateBuffetMonster(Entity* monster, BuffetType buffetType)
{
    switch (buffetType)
    {
        case CommonBuffetHostile:
            CreateBuffetMonster1(monster);
            break;
        default:
            break;
    }
}

void CreateBuffetMonster1(Entity* monster)
{
    Entity* Buffet = calloc(1,sizeof(Entity));
    Buffet->type = buffet;
    Buffet->attr = monster->attr;
    Buffet->ID = ID_LIBRARY++;
    Buffet->x = monster->x+monster->w/2;
    Buffet->y = monster->y+monster->h/2;
    Buffet->w = SQUARE_SIZE/5;
    Buffet->h = SQUARE_SIZE/5;
    Buffet->MoveSpeedLimit = MONSTER_BUFFET_SPEED;
    Buffet->MoveWay = Straight;
    Buffet->vx = monster->vx*Buffet->MoveSpeedLimit;
    Buffet->vy = monster->vy*Buffet->MoveSpeedLimit;
    Buffet->IsMoveable = true;
    Buffet->MoveSpeedLimit = MONSTER_BUFFET_SPEED;
    Buffet->IsTemporary = true;
    Buffet->DelayTime = 60;
    Buffet->CanHurt = true;
    Buffet->DamageValue = monster->DamageValue;
    Buffet->surface = IMG_Load("./external/image/buffet.png");
    AppendEntity(&(room->entities),Buffet);
}

void CreateBarrier1(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = barrier1;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->surface = IMG_Load("./external/image/wall1.png");
    ROOM->Squares[y][x].IsReach = false;
    AppendEntity(&(ROOM->entities),Barrier);
}
