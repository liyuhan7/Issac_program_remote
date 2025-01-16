//
// Created by 24125 on 25-1-15.
//
#include "common.h"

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
    }else
    {
        entities->tail->next = entity;
        entity->next = NULL;
    }
}

Entity* CreateEntity(EntityType type)
{
    Entity* entity = (Entity*)calloc(1,sizeof(Entity));
    if(entity == NULL)
    {
        return NULL;
    }else
    {
        if (type == player)
        {
            entity->x = 7*SQUARE_SIZE;
            entity->y = 4*SQUARE_SIZE;
            entity->IsMoveable = true;
            entity->MoveSpeed = 1;
            entity->MoveWay = Straight;
            entity->IsLive = true;
            entity->hp_max = 6;
            entity->hp = 6;
            entity->CanShoot = true;
            entity->ShootSpeed = 3;
            entity->CanHurt = false;
            entity->HurtValue = 0;
            entity->HaveShield = false;
            entity->ShieldValue = 0;
            entity->surface = IMG_Load("./external/image/Mayi_left.png");
        }
        return entity;
    }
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
