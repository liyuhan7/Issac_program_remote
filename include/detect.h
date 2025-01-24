//
// Created by 24125 on 25-1-19.
//

#ifndef DETECT_H
#define DETECT_H

#include "common.h"

void IsLimitValue(int*,const int);

void DetectPlayer();

void DetectEntity();

void DetectBullet(Entity*);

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

void DetectPlayerHurt(Entity*);

void DetectPickUpProp(Entity*);

bool JudgeTargetInBombRange(Entity*, Entity*);

bool JudgePlayerInBombRange(Entity*);

Room* RoomOfTheDoor(Square*);


#endif //DETECT_H
