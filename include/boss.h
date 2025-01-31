//
// Created by 24125 on 25-1-27.
//

#ifndef BOSS_H
#define BOSS_H

#include "common.h"

void CreateBoss(BossType,Room*);

void CreateMonstro(Room*);

void DoBoss();

void MoveBoss();

void DetectBoss();

void ShootBoss();

void SkillBoss();

void CreateBossBuffet(int);

void CreateBuffetBoss(double,double);

void CreateFlyDuke(Room*);

void CreateGurdy(Room*);



#endif //BOSS_H
