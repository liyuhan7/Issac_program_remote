//
// Created by 24125 on 25-1-15.
//
#include "common.h"
extern unsigned long long ID_LIBRARY;
extern Room* room;

bool IsEmpty(EntityList* entities)
{
    return entities->head == NULL;
}

void AppendEntity(EntityList* entities,Entity* entity)
{
    if(IsEmpty(entities))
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
    if(IsEmpty(entities) || entity == NULL)return;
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

void CreateEntity(EntityType type,Room* ROOM)
{
    if (type == player)
    {
        CreatePlayer(ROOM);
    }else if(type == monster)
    {
        CreateMonster(ROOM);
    }
}

void CreatePlayer(Room* ROOM)
{
    Entity* entity = (Entity*)calloc(1,sizeof(Entity));
    entity->type = player;
    entity->attr = friendly;
    entity->ID = ID_LIBRARY++;
    entity->x = 7*SQUARE_SIZE;
    entity->y = 4*SQUARE_SIZE;
    entity->w = SQUARE_SIZE;
    entity->h = SQUARE_SIZE;
    entity->facing = C;
    entity->IsMoveable = true;
    entity->MoveSpeedLimit = 10;
    entity->MoveWay = Straight;
    entity->IsLive = true;
    entity->hp_max = 6;
    entity->hp = 6;
    entity->CanShoot = true;
    entity->ShootSpeed = 10;
    entity->ShootDelay = 10;
    entity->CanHurt = false;
    entity->DamageValue = 0;
    entity->HaveShield = false;
    entity->ShieldValue = 0;
    entity->surface = IMG_Load("./external/image/Mayi_left.png");
    AppendEntity(&(ROOM->entities),entity);
}

void CreateBullet(Entity* entity)
{
    Entity* Bullet = calloc(1,sizeof(Entity));
    Bullet->type = bullet;
    Bullet->attr = entity->attr;
    Bullet->ID = ID_LIBRARY++;
    Bullet->w = SQUARE_SIZE/5;
    Bullet->h = SQUARE_SIZE/5;
    Bullet->MoveSpeedLimit = 10;
    Bullet->MoveWay = Straight;
    switch(entity->ShootVector)
    {
    case U:
        Bullet->x = entity->x+(entity->w-Bullet->w)/2;
        Bullet->y = entity->y-Bullet->h;
        Bullet->vy = -Bullet->MoveSpeedLimit;
        break;
    case D:
        Bullet->x = entity->x+(entity->w-Bullet->w)/2;;
        Bullet->y = entity->y+entity->h;
        Bullet->vy = Bullet->MoveSpeedLimit;
        break;
    case L:
        Bullet->x = entity->x-Bullet->w;;
        Bullet->y = entity->y+(entity->h-Bullet->h)/2;
        Bullet->vx = -Bullet->MoveSpeedLimit;
        break;
    case R:
        Bullet->x = entity->x+entity->w;;
        Bullet->y = entity->y+(entity->w-Bullet->w)/2;
        Bullet->vx = Bullet->MoveSpeedLimit;
        break;
    }
    if (Bullet->vx == 0)Bullet->vx += entity->vx;
    if (Bullet->vy == 0)Bullet->vy += entity->vy;
    Bullet->facing = entity->ShootVector;
    Bullet->IsMoveable = true;
    Bullet->IsTemporary = true;
    Bullet->DelayTime = 40;
    Bullet->CanHurt = true;
    Bullet->DamageValue = 1;
    Bullet->surface = IMG_Load("./external/image/buffet.png");
    AppendEntity(&(room->entities),Bullet);
}

void CreateMonster(Room* ROOM)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = 9*SQUARE_SIZE;
    Monster->y = 3*SQUARE_SIZE;//TODO
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeedLimit = 3;
    Monster->IsLive = true;
    Monster->hp_max = 3;
    Monster->hp = 3;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 200;
    Monster->surface = IMG_Load("./external/image/Isaac.png");
    AppendEntity(&(ROOM->entities),Monster);
}
