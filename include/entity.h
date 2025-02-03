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

void DisplaceEntity(EntityList*,Entity*);

void CreateBuffetPlayer();

Entity* QueryEntity(EntityList*,unsigned long long);

void RemoveEntity(EntityList*,Entity*);

void CreateBomb(BombType);

void BombBlast(Entity*);

void CreateBarrier(BarrierType,Room*,int,int);

void CreateEntities(Room*,EntityType (*)[COMMON_ROOM_WIDTH][2]);

void CreateBuffetMonster(Entity*,BuffetType,double,double);

void CreateRock1(Room*,int,int);

void CreateRock2(Room*,int,int);

void CreateRock3(Room*,int,int);

void CreateRedFire(Room*,int,int);

void CreateBlueFire(Room*,int,int);

void CreateBombRock(Room*,int,int);

void CreateSpike(Room*,int,int);

void CreateShit(Room*,int,int);

void CreateMetalBlock(Room*,int,int);

void CreateCobWebs(Room*,int,int);

void CreateShopKeeper(Room*,int,int);

void CreateIsaac(Room*,int,int);

void CreateBuffetPlayer1();

void CreateBuffetMonster1(Entity*,double,double);

void CreateCommonBomb();

void CreateBuffetOthers(Entity*,double,double);

void CreateBloodBuffet();

void Blast(Entity*);



#endif //ENTITY_H
