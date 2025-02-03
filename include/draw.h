//
// Created by 24125 on 25-1-11.
//

#ifndef DRAW_H
#define DRAW_H

#include "common.h"
#include "structs.h"

void LoadDelay();

void DrawInterfaceMayi();

void DrawDeathInterface();

void DrawTittle();

void DrawHintText();

void DrawSquare(Square*);

void DrawEntities(EntityList*);

void DrawPlayerIcon();

void DrawPlayer();

void DrawInvincible();

void DrawEntity(Entity*);

void DrawPlayerProps();

void DrawPickUpPropEffect();

void DrawPlayerSelect();

#endif //DRAW_H
