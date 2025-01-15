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
            entity->x = 8.0;
            entity->y = 5.5;
            entity->facing = center;
            entity->IsMoveable = true;
            entity->MoveSpeed = 5;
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
            entity->surface = IMG_Load("./external/image/Mayi.png");
        }
        return entity;
    }
}
