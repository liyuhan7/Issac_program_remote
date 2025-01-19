//
// Created by 24125 on 25-1-15.
//


#ifndef PLAYER_H
#define PLAYER_H

#include "common.h"

Entity* InitPlayer(Room*);

void DoPlayer(Room*,Entity*);

void ToMovePlayer(Room*,Entity*);

void ShootPlayer(Room*,Entity*);

bool JudgeLocationValid(Room*,Entity*);

#endif //PLAYER_H
