//
// Created by 24125 on 25-1-15.
//
#include "common.h"
extern unsigned long long ID_LIBRARY;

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

Entity* CreateEntity(EntityType type,Room* room)
{
    Entity* entity = (Entity*)calloc(1,sizeof(Entity));
    if(entity == NULL)
    {
        return NULL;
    }else
    {
        if (type == player)
        {
            entity->type = player;
            CreatePlayer(entity);
        }else if(type == buffet)
        {
            entity->type = buffet;
            CreateBuffet(room,entity);
        }else if(type == monster)
        {
            entity->type = monster;
            CreateMonster(entity);
        }
        return entity;
    }
}

void CreatePlayer(Entity* entity)
{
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
    entity->HurtValue = 0;
    entity->HaveShield = false;
    entity->ShieldValue = 0;
    entity->surface = IMG_Load("./external/image/Mayi_left.png");
}

void CreateBuffet(Room* room,Entity* buffet)
{
    buffet->ID = ID_LIBRARY++;
    Entity* player = room->entities.head;
    buffet->w = SQUARE_SIZE/5;
    buffet->h = SQUARE_SIZE/5;
    buffet->MoveSpeedLimit = 10;
    buffet->MoveWay = Straight;
    switch(player->ShootVector)
    {
    case U:
        buffet->x = player->x+(player->w-buffet->w)/2;
        buffet->y = player->y-buffet->h;
        buffet->vy = -buffet->MoveSpeedLimit;
        break;
    case D:
        buffet->x = player->x+(player->w-buffet->w)/2;;
        buffet->y = player->y+player->h;
        buffet->vy = buffet->MoveSpeedLimit;
        break;
    case L:
        buffet->x = player->x-buffet->w;;
        buffet->y = player->y+(player->h-buffet->h)/2;
        buffet->vx = -buffet->MoveSpeedLimit;
        break;
    case R:
        buffet->x = player->x+player->w;;
        buffet->y = player->y+(player->w-buffet->w)/2;
        buffet->vx = buffet->MoveSpeedLimit;
        break;
    }
    buffet->vx += room->entities.head->vx;
    IsLimitValue(&buffet->vx,buffet->MoveSpeedLimit);
    IsLimitValue(&buffet->vy,buffet->MoveSpeedLimit);
    buffet->vy += room->entities.head->vy;
    buffet->facing = room->entities.head->ShootVector;
    buffet->IsMoveable = true;
    buffet->IsTemporary = true;
    buffet->DelayTime = 40;
    buffet->CanHurt = true;
    buffet->HurtValue = 1;
    buffet->surface = IMG_Load("./external/image/buffet.png");
}



void CreateMonster(Entity* Monster)
{
    Monster->ID = ID_LIBRARY++;
    Monster->x = 9*SQUARE_SIZE;
    Monster->y = 3*SQUARE_SIZE;//TODO
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsLive = true;
    Monster->hp_max = 3;
    Monster->hp = 3;
    Monster->CanHurt = true;
    Monster->HurtValue = 1;
    Monster->surface = IMG_Load("./external/image/Isaac.png");
}
