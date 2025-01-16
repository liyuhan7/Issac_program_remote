//
// Created by 24125 on 25-1-15.
//

#ifndef ENTITY_H
#define ENTITY_H

#include "common.h"

bool IsEmpty(EntityList*);

void AppendEntity(EntityList*, Entity*);

Entity* CreateEntity(EntityType);

void FreeEntity(EntityList*);


#endif //ENTITY_H
