//
// Created by 24125 on 25-1-23.
//

#ifndef PROP_H
#define PROP_H

#include "common.h"

void CreateProp(PropType,Room*,int,int);

void DetectPickUpProp(Entity*);

void BlackHeartBlast();

void FlagCondition(Entity*);

void CreateWholeHeart(Room*,int,int);

void CreateHalfHeart(Room*,int,int);

void CreateSoulHeart(Room*,int,int);

void CreateBlackHeart(Room*,int,int);

void CreateCoin(Room*,int,int);

void ChargeProp();

void CreateKey(Room*,int,int);

void CreateBombProp(Room*,int,int);

void CreateCommonBox(Room*,int,int);

void CreateRedBox(Room*,int,int);

void CreateGoldenBox(Room*,int,int);

void CreateYumHeart(Room*,int,int);

void CreateBrotherBobbyProp(Room*,int,int);

void CreateCricketHead(Room*,int,int);

void CreateHaloOfFilesProp(Room*,int,int);

void CreateWoodenSpoon(Room*,int,int);

void CreateSadOnion(Room*,int,int);

void CreateMark(Room*,int,int);

void CreatePentagram(Room*,int,int);

void CreateGuppyPaw(Room*,int,int);

void CreateMartyrBlood(Room*,int,int);

void CreateLittleMushroom(Room*,int,int);

void CreateMagicMushroom(Room*,int,int);

void CreateSwallowCoin(Room*,int,int);

void SwallowCoinEffect();

void CreateBlindRage(Room*,int,int);

void CreateCardFool(Room*,int,int);

void CreateCardEmpress(Room*,int,int);

void CreateCardEmperor(Room*,int,int);

void CreateCardHierophant(Room*,int,int);

void CreateCardLovers(Room*,int,int);

void CreateCardJustice(Room*,int,int);

void CreatePill(Room*,int,int);

void CreateMysteriousCandy(Room*,int,int);

void CreateCallus(Room*,int,int);

void CreateDeathBook(Room*,int,int);

void CreateCbook(Room*,int,int);

#endif //PROP_H
