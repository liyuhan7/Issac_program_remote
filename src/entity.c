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

void CreateEntity(EntityType type,Room* ROOM,int x,int y)
{
    if(type == monster)
    {
        CreateMonster1(ROOM,x,y);
    }else if(type == barrier)
    {
        CreateBarrier(ROOM,x,y);
    }else if (type == prop)
    {
        CreateProp(ROOM,x,y);
    }
}

void CreatePlayer()
{
    player->attr = friendly;
    player->x = 7*SQUARE_SIZE;
    player->y = 4*SQUARE_SIZE;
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
    player->Money = 0;
    player->BombNumber = 10;
    player->BombDelay = 10;
    player->KeyNumber = 2;
    player->IsInvincible = false;
    player->surface = IMG_Load("./external/image/Mayi_left.png");
}

void CreateBulletPlayer()
{
    Entity* Bullet = calloc(1,sizeof(Entity));
    Bullet->type = bullet;
    Bullet->attr = player->attr;
    Bullet->ID = ID_LIBRARY++;
    Bullet->w = SQUARE_SIZE/5;
    Bullet->h = SQUARE_SIZE/5;
    Bullet->MoveSpeedLimit = 10;
    Bullet->MoveWay = Straight;
    switch(player->ShootVector)
    {
    case U:
        Bullet->x = player->x+(player->w-Bullet->w)/2;
        Bullet->y = player->y-Bullet->h;
        Bullet->vy = -Bullet->MoveSpeedLimit;
        break;
    case D:
        Bullet->x = player->x+(player->w-Bullet->w)/2;;
        Bullet->y = player->y+player->h;
        Bullet->vy = Bullet->MoveSpeedLimit;
        break;
    case L:
        Bullet->x = player->x-Bullet->w;;
        Bullet->y = player->y+(player->h-Bullet->h)/2;
        Bullet->vx = -Bullet->MoveSpeedLimit;
        break;
    case R:
        Bullet->x = player->x+player->w;;
        Bullet->y = player->y+(player->w-Bullet->w)/2;
        Bullet->vx = Bullet->MoveSpeedLimit;
        break;
    }
    if (Bullet->vx == 0)Bullet->vx += player->vx;
    if (Bullet->vy == 0)Bullet->vy += player->vy;
    Bullet->facing = player->ShootVector;
    Bullet->IsMoveable = true;
    Bullet->IsTemporary = true;
    Bullet->DelayTime = 40;
    Bullet->CanHurt = true;
    Bullet->DamageValue = player->DamageValue;
    Bullet->surface = IMG_Load("./external/image/buffet.png");
    AppendEntity(&(room->entities),Bullet);
}


void CreateBomb()
{
    Entity* Bomb = (Entity*)calloc(1,sizeof(Entity));
    Bomb->type = BombEntity;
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

void CreateBarrier(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->surface = IMG_Load("./external/image/wall1.png");
    ROOM->Squares[y][x].IsReach = false;
    AppendEntity(&(ROOM->entities),Barrier);
}



