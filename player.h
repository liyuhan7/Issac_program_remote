//
// Created by 24125 on 25-1-15.
//


#ifndef PLAYER_H
#define PLAYER_H

#include "common.h"

Entity* InitPlayer();

void DoPlayer(Room*,Entity*,SDL_Event*,Uint32*,bool*);

void MovePlayer(Room*,Entity*,int,int);

bool JudgeLocationValid(Room*,Entity*);

#endif //PLAYER_H
