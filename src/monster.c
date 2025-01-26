//
// Created by 24125 on 25-1-23.
//
#include "common.h"
extern unsigned long long ID_LIBRARY;

void CreateMonster(MonsterType type,Room* ROOM,int x ,int y)
{
    switch (type)
    {
    case Isaac:
        CreateIssac(ROOM,x,y);
        break;
    case ShootIsaac:
        CreateMonster2(ROOM,x,y);
        break;
    default:
        break;
    }
}

void CreateIssac(Room* ROOM,int x,int y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Isaac;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeedLimit = 3;
    Monster->MoveDelay = 5;
    Monster->IsLive = true;
    Monster->hp_max = 3;
    Monster->hp = 3;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 200;
    Monster->surface = IMG_Load("./external/image/Isaac.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateMonster2(Room* ROOM,int x,int y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = ShootIsaac;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveDelay = 5;
    Monster->MoveSpeedLimit = 2;
    Monster->IsLive = true;
    Monster->hp_max = 3;
    Monster->hp = 3;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 300;
    Monster->CanShoot = true;
    Monster->ShootSpeed = 180;
    Monster->ShootDelay = 180;
    Monster->surface = IMG_Load("./external/image/Isaac.png");
    AppendEntity(&(ROOM->entities),Monster);
}
