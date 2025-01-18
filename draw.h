//
// Created by 24125 on 25-1-11.
//

#ifndef DRAW_H
#define DRAW_H

#include "common.h"
#include "structs.h"

void DrawInterfaceMayi(SDL_Renderer*);

void DrawTittle(SDL_Window*,SDL_Renderer*);

void DrawHintText(SDL_Window*,SDL_Renderer*);

void DrawSquare(Square*,SDL_Renderer*);

void DrawEntities(EntityList*,SDL_Renderer*);

void DrawPlayerIcon(SDL_Renderer*,Entity*);

void  DrawInvincible(SDL_Renderer*,Entity*);

#endif //DRAW_H
