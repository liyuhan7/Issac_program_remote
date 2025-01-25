//
// Created by 24125 on 25-1-15.
//

#ifndef ENTITY_H
#define ENTITY_H

#include "common.h"

bool IsEmptyRoom(EntityList*);

void AppendEntity(EntityList*, Entity*);

void CreateEntity(EntityType,Room*,int,int);

void FreeEntity(EntityList*);

void CreatePlayer();

void CreateBuffetPlayer();

Entity* QueryEntity(EntityList*,unsigned long long);

void RemoveEntity(EntityList*,Entity*);

void CreateBomb();

void BombBlast(Entity*);

void CreateBarrier(Room*,int,int);

void CreateEntities(Room*,EntityType (*)[COMMON_ROOM_WIDTH]);

void CreateBuffetMonster(Entity*);


#endif //ENTITY_H
