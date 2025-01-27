//
// Created by 24125 on 25-1-23.
//
#include "common.h"
extern unsigned long long ID_LIBRARY;

void CreateMonster(MonsterType type,Room* ROOM,int x ,int y)
{
    switch (type)
    {
    case Gaper:
        CreateGaper(ROOM,x,y);
        break;
    case ShootGaper:
        CreateShootGaper(ROOM,x,y);
        break;
    case CommonFly:
        CreateCommonFly(ROOM,x,y);
        break;
    case RedFly:
        CreateRedFly(ROOM,x,y);
        break;
    case Pooter:
        CreatePooter(ROOM,x,y);
        break;
    case FrowningGaper:
        CreateFrowningGaper(ROOM,x,y);
        break;
    case Mulligan:
        CreateMulligan(ROOM,x,y);
        break;
    default:
        break;
    }
}

void CreateGaper(Room* ROOM,int x,int y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Gaper;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeed = 3;
    Monster->MoveDelay = 5;
    Monster->IsLive = true;
    Monster->hp_max = 3;
    Monster->hp = 3;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 200;
    Monster->surface = IMG_Load("./external/image/Gaper1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = IMG_Load("./external/image/Gaper1.png");
    Monster->surface2 = IMG_Load("./external/image/Gaper2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateShootGaper(Room* ROOM,int x,int y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = ShootGaper;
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
    Monster->MoveSpeed = 2;
    Monster->IsLive = true;
    Monster->hp_max = 3;
    Monster->hp = 3;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 300;
    Monster->CanShoot = true;
    Monster->ShootSpeed = 120;
    Monster->ShootDelay = 120;
    Monster->surface = IMG_Load("./external/image/Gaper1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = IMG_Load("./external/image/Gaper1.png");
    Monster->surface2 = IMG_Load("./external/image/Gaper2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateCommonFly(Room* ROOM,int x,int y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = CommonFly;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeed = 3;
    Monster->MoveDelay = 5;
    Monster->IsLive = true;
    Monster->hp_max = 1;
    Monster->hp = 1;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 300;
    Monster->CanFly = true;
    Monster->surface = IMG_Load("./external/image/CommonFly1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = IMG_Load("./external/image/CommonFly1.png");
    Monster->surface2 = IMG_Load("./external/image/CommonFly2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateRedFly(Room* ROOM,int x,int y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = RedFly;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeed = 3;
    Monster->MoveDelay = 5;
    Monster->IsLive = true;
    Monster->hp_max = 2;
    Monster->hp = 2;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 300;
    Monster->CanFly = true;
    Monster->surface = IMG_Load("./external/image/RedFly1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = IMG_Load("./external/image/RedFly1.png");
    Monster->surface2 = IMG_Load("./external/image/RedFly2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreatePooter(Room* ROOM,int x,int y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Pooter;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeed = 3;
    Monster->MoveDelay = 5;
    Monster->IsLive = true;
    Monster->hp_max = 2;
    Monster->hp = 2;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 300;
    Monster->CanFly = true;
    Monster->CanShoot = true;
    Monster->ShootSpeed = 120;
    Monster->ShootDelay = 120;
    Monster->surface = IMG_Load("./external/image/Pooter1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = IMG_Load("./external/image/Pooter1.png");
    Monster->surface2 = IMG_Load("./external/image/Pooter2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateFrowningGaper(Room* ROOM,int x,int y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = FrowningGaper;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeed = 3;
    Monster->MoveDelay = 5;
    Monster->IsLive = true;
    Monster->hp_max = 3;
    Monster->hp = 3;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 200;
    Monster->surface = IMG_Load("./external/image/Gaper1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = IMG_Load("./external/image/Gaper1.png");
    Monster->surface2 = IMG_Load("./external/image/Gaper2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateMulligan(Room* ROOM,int x, int y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Mulligan;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE*6/5;
    Monster->h = SQUARE_SIZE*6/5;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeed = 3;
    Monster->MoveDelay = 5;
    Monster->IsLive = true;
    Monster->hp_max = 5;
    Monster->hp = 5;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 200;
    Monster->surface = IMG_Load("./external/image/Mulligan1.png");
    AppendEntity(&(ROOM->entities),Monster);
}