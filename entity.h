//
// Created by 24125 on 25-1-15.
//

#ifndef ENTITY_H
#define ENTITY_H

#include "common.h"

bool IsEmpty(EntityList*);

void AppendEntity(EntityList*, Entity*);

void CreateEntity(EntityType,Room*);

void FreeEntity(EntityList*);

void CreatePlayer(Room*);

void CreateBullet(Entity*);

Entity* QueryEntity(EntityList*,unsigned long long);

void RemoveEntity(EntityList*,Entity*);

void CreateMonster(Room*);


#endif //ENTITY_H
