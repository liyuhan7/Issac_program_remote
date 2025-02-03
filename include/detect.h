//
// Created by 24125 on 25-1-19.
//

#ifndef DETECT_H
#define DETECT_H

#include "common.h"

void IsLimitValue(int*,const int);

void DetectRoom();

void DetectPlayer();

void DetectEntity();

void DetectBonus();

void DetectBuffet(Entity*);

void DetectMonster(Entity*);

void DetectBomb(Entity*);

Room* PlayerReachDoor();

bool JudgeCrashPlayer(Entity*);

bool JudgeCrashEntity(Entity*, Entity*);

bool JudgeMonsterRange(Entity*);

bool JudgeLocationValidEntity(Entity*);

bool JudgeLocationValidPlayer();

bool DetectExistMonster();

void DetectDoorSituation();

bool DetectPlayerHurt(Entity*);

bool JudgeTargetInBombRange(Entity*, Entity*);

bool JudgePlayerInBombRange(Entity*);

bool JudgePickUpProp(Entity*);

Room* RoomOfTheDoor(Square*,Room*);

void UpdateMonsterSurface(Entity*);

bool JudgeIsReachDoor(Square*);

void DetectBarrier(Entity*);

void DetectSack(Entity*);

void DetectBoil(Entity*);

void DetectMaw(Entity*);

void DetectHost(Entity*);

#endif //DETECT_H
