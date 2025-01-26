//
// Created by 24125 on 25-1-15.
//

#ifndef ENTITY_H
#define ENTITY_H

#include "common.h"

bool IsEmptyRoom(EntityList*);

void AppendEntity(EntityList*, Entity*);

void CreateEntity(EntityType,int,Room*,int,int);

void FreeEntity(EntityList*);

void CreatePlayer();

void CreateBuffetPlayer(BuffetType);

Entity* QueryEntity(EntityList*,unsigned long long);

void RemoveEntity(EntityList*,Entity*);

void CreateBomb(BombType);

void BombBlast(Entity*);

void CreateBarrier(BarrierType,Room*,int,int);

void CreateEntities(Room*,EntityType (*)[COMMON_ROOM_WIDTH][2]);

void CreateBuffetMonster(Entity*,BuffetType);

void CreateBarrier1(Room*,int,int);

void CreateBuffetPlayer1();

void CreateBuffetMonster1(Entity*);

void CreateCommonBomb();



#endif //ENTITY_H
