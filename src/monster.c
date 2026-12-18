//
// Created by 24125 on 25-1-23.
//
#include <math.h>

#include "common.h"

void CreateMonster(MonsterType type,Room* ROOM,double x ,double y)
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
    case Clotty:
        CreateClotty(ROOM,x,y);
        break;
    case Hopper:
        CreateHopper(ROOM,x,y);
        break;
    case Trite:
        CreateTrite(ROOM,x,y);
        break;
    case Spider:
        CreateSpider(ROOM,x,y);
        break;
    case LongLegsSpider:
        CreateLongLegsSpider(ROOM,x,y);
        break;
    case BabyLongLegs:
        CreateBabyLongLegs(ROOM,x,y);
        break;
    case Sack:
        CreateSack(ROOM,x,y);
        break;
    case Boil:
        CreateBoil(ROOM,x,y);
        break;
    case Maggot:
        CreateMaggot(ROOM,x,y);
        break;
    case Charger:
        CreateCharger(ROOM,x,y);
        break;
    case Maw:
        CreateMaw(ROOM,x,y);
        break;
    case Host:
        CreateHost(ROOM,x,y);
        break;
    case Dip:
        CreateDip(ROOM,x,y);
        break;
    case Squirt:
        CreateSquirt(ROOM,x,y);
        break;
    default:
        break;
    }
}

void CreateGaper(Room* ROOM,double x,double y)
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
    Monster->surface = AssetLoadSurface("./external/image/Gaper1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Gaper1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Gaper2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateShootGaper(Room* ROOM,double x,double y)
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
    Monster->ShootSpeed = 90;
    Monster->ShootDelay = 90;
    Monster->ShootRange = 30;
    Monster->IsMoveable = true;
    Monster->surface = AssetLoadSurface("./external/image/Gaper1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Gaper1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Gaper2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateCommonFly(Room* ROOM,double x,double y)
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
    Monster->DetectWay = Round;
    Monster->DetectRange = 300;
    Monster->CanFly = true;
    Monster->surface = AssetLoadSurface("./external/image/CommonFly1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/CommonFly1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/CommonFly2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateRedFly(Room* ROOM,double x,double y)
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
    Monster->surface = AssetLoadSurface("./external/image/RedFly1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/RedFly1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/RedFly2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreatePooter(Room* ROOM,double x,double y)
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
    Monster->ShootSpeed = 90;
    Monster->ShootDelay = 90;
    Monster->ShootRange = 30;
    Monster->surface = AssetLoadSurface("./external/image/Pooter1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Pooter1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Pooter2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateFrowningGaper(Room* ROOM,double x,double y)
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
    Monster->surface = AssetLoadSurface("./external/image/Gaper1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Gaper1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Gaper2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateMulligan(Room* ROOM,double x,double y)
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
    Monster->surface = AssetLoadSurface("./external/image/Mulligan1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Mulligan1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Mulligan2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateBrotherBobbyEntity()
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = prop;
    Monster->DetailType = BrotherBobby;
    Monster->attr = friendly;
    Monster->ID = ID_LIBRARY++;
    Monster->x = player->x-SQUARE_SIZE;
    Monster->y = player->y-SQUARE_SIZE;
    Monster->w = SQUARE_SIZE/5*4;
    Monster->h = SQUARE_SIZE/5*4;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeed = 10;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster -> DetectWay = Round;
    Monster -> DetectRange = 200;
    Monster-> CanShoot = true;
    Monster -> ShootSpeed = 40;
    Monster -> ShootDelay = 0;
    Monster -> ShootRange = 40;
    Monster->surface = AssetLoadSurface("./external/image/BrotherBobby.png");
    AppendEntity(&(player->props),Monster);
}

void CreateHaloOfFilesEntity()
{
    for (int i = 0 ; i < 2; i++)
    {
        Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
        Monster->type = prop;
        Monster->DetailType = HaloOfFiles;
        Monster->attr = friendly;
        Monster->ID = ID_LIBRARY++;
        Monster->radius = 40;
        if (i)
        {
            Monster->angle = 90;
            Monster->x = player->x+cos(Monster->angle * M_PI / 180)*Monster->radius;
            Monster->y = player->y+sin(Monster->angle * M_PI / 180)*Monster->radius;
        }else
        {
            Monster->angle = 270;
            Monster->x = player->x+cos(Monster->angle * M_PI / 180)*Monster->radius;
            Monster->y = player->y+sin(Monster->angle * M_PI / 180)*Monster->radius;
        }
        Monster->w = SQUARE_SIZE/5*4;
        Monster->h = SQUARE_SIZE/5*4;
        Monster->facing = C;
        Monster->IsMoveable = true;
        Monster->MoveWay = Round;
        Monster->MoveSpeed = 5;
        Monster->MoveDelay = 5;
        Monster->CanHurt = true;
        Monster->DamageValue = 1;
        Monster->surface = AssetLoadSurface("./external/image/FriendlyFly1.png");
        Monster->SurfaceSituation = 1;
        Monster->surface1 = AssetLoadSurface("./external/image/FriendlyFly1.png");
        Monster->surface2 = AssetLoadSurface("./external/image/FriendlyFly2.png");
        AppendEntity(&(player->props),Monster);
    }
}

void CreateClotty(Room* ROOM,double x,double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Clotty;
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
    Monster->ShootRange = 30;
    Monster->CanHurt = true;
    Monster->IsLive = true;
    Monster->hp_max = 5;
    Monster->hp = 5;
    Monster->DamageValue = 1;
    Monster->IsFree = true;
    Monster->surface = AssetLoadSurface("./external/image/Clotty1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Clotty1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Clotty2.png");
    AppendEntity(&ROOM->entities,Monster);
}

void CreateHopper(Room* ROOM,double x,double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Hopper;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Jump;
    Monster->MoveSpeed = SQUARE_SIZE;
    Monster->MoveDelay = 90;
    Monster->CanHurt = true;
    Monster->IsLive = true;
    Monster->hp_max = 2;
    Monster->hp = 2;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 200;
    Monster->surface = AssetLoadSurface("./external/image/Hopper1.png");
    Monster->SurfaceSituation = 0;
    Monster->surface1 = AssetLoadSurface("./external/image/Hopper1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Hopper2.png");
    AppendEntity(&ROOM->entities,Monster);
}

void CreateTrite(Room* ROOM,double x,double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Trite;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Jump;
    Monster->MoveSpeed = SQUARE_SIZE*3/2;
    Monster->MoveDelay = 120;
    Monster->CanHurt = true;
    Monster->IsLive = true;
    Monster->hp_max = 4;
    Monster->hp = 4;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 200;
    Monster->surface = AssetLoadSurface("./external/image/Trite1.png");
    Monster->SurfaceSituation = 0;
    Monster->surface1 = AssetLoadSurface("./external/image/Trite1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Trite2.png");
    AppendEntity(&ROOM->entities,Monster);
}

void CreateSpider(Room* ROOM,double x,double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Spider;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeed = 6;
    Monster->MoveDelay = 5;
    Monster->IsLive = true;
    Monster->hp_max = 1;
    Monster->hp = 1;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 200;
    Monster->surface = AssetLoadSurface("./external/image/Spider1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Spider1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Spider2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateLongLegsSpider(Room* ROOM,double x,double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = LongLegsSpider;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeed = 8;
    Monster->MoveDelay = 5;
    Monster->IsLive = true;
    Monster->hp_max = 4;
    Monster->hp = 4;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 200;
    Monster->ShootRange = 30;
    Monster->surface = AssetLoadSurface("./external/image/LongLegsSpider1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/LongLegsSpider1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/LongLegsSpider2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateBabyLongLegs(Room* ROOM,double x,double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = BabyLongLegs;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->facing = C;
    Monster->IsMoveable = true;
    Monster->MoveWay = Straight;
    Monster->MoveSpeed = 8;
    Monster->MoveDelay = 5;
    Monster->IsLive = true;
    Monster->hp_max = 4;
    Monster->hp = 4;
    Monster->CanHurt = true;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 200;
    Monster->ShootRange = 30;
    Monster->surface = AssetLoadSurface("./external/image/BabyLongLegs1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/BabyLongLegs1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/BabyLongLegs2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateSack(Room* ROOM,double x, double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Sack;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->IsLive = true;
    Monster->hp_max = 10;
    Monster->hp = 4;
    Monster->surface = AssetLoadSurface("./external/image/Sack4.png");
    Monster->SurfaceSituation = 0;
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateBoil(Room* ROOM,double x, double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Boil;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->IsLive = true;
    Monster->hp_max = 10;
    Monster->hp = 4;
    Monster->ShootRange = 30;
    Monster->surface = AssetLoadSurface("./external/image/Boil4.png");
    Monster->SurfaceSituation = 0;
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateMaggot(Room* ROOM,double x,double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Maggot;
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
    Monster->CanHurt = true;
    Monster->IsLive = true;
    Monster->hp_max = 2;
    Monster->hp = 2;
    Monster->DamageValue = 1;
    Monster->IsFree = true;
    Monster->surface = AssetLoadSurface("./external/image/Maggot1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Maggot1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Maggot2.png");
    AppendEntity(&ROOM->entities,Monster);
}

void CreateDip(Room* ROOM,double x,double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Dip;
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
    Monster->CanHurt = true;
    Monster->IsLive = true;
    Monster->hp_max = 1;
    Monster->hp = 1;
    Monster->DamageValue = 1;
    Monster->IsFree = true;
    Monster->surface = AssetLoadSurface("./external/image/Dip1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Dip1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Dip2.png");
    AppendEntity(&ROOM->entities,Monster);
}

void CreateSquirt(Room* ROOM,double x,double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Squirt;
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
    Monster->CanHurt = true;
    Monster->IsLive = true;
    Monster->hp_max = 3;
    Monster->hp = 3;
    Monster->DamageValue = 1;
    Monster->DetectWay = Round;
    Monster->DetectRange = 200;
    Monster->surface = AssetLoadSurface("./external/image/Squirt1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Squirt1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Squirt2.png");
    AppendEntity(&ROOM->entities,Monster);
}

void CreateCharger(Room* ROOM,double x,double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Charger;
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
    Monster->CanHurt = true;
    Monster->IsLive = true;
    Monster->hp_max = 3;
    Monster->hp = 3;
    Monster->DamageValue = 1;
    Monster->DetectWay = Straight;
    Monster->DetectRange = 200;
    Monster->surface = AssetLoadSurface("./external/image/Charger1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Charger1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Charger2.png");
    AppendEntity(&ROOM->entities,Monster);
}

void CreateMaw(Room* ROOM,double x, double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Maw;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->IsLive = true;
    Monster->hp_max = 4;
    Monster->hp = 4;
    Monster->ShootRange = 40;
    Monster->DetectWay = Round;
    Monster->DetectRange = 300;
    Monster->surface = AssetLoadSurface("./external/image/Maw1.png");
    Monster->SurfaceSituation = 1;
    Monster->surface1 = AssetLoadSurface("./external/image/Maw1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Maw2.png");
    AppendEntity(&(ROOM->entities),Monster);
}

void CreateHost(Room* ROOM,double x, double y)
{
    Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
    Monster->type = monster;
    Monster->DetailType = Host;
    Monster->attr = hostile;
    Monster->ID = ID_LIBRARY++;
    Monster->x = x*SQUARE_SIZE;
    Monster->y = y*SQUARE_SIZE;
    Monster->w = SQUARE_SIZE;
    Monster->h = SQUARE_SIZE;
    Monster->IsLive = true;
    Monster->hp_max = 6;
    Monster->hp = 6;
    Monster->ShootRange = 40;
    Monster->DetectWay = Round;
    Monster->DetectRange = 250;
    Monster->IsInvincible = true;
    Monster->surface = AssetLoadSurface("./external/image/Host1.png");
    Monster->SurfaceSituation = 0;
    Monster->surface1 = AssetLoadSurface("./external/image/Host1.png");
    Monster->surface2 = AssetLoadSurface("./external/image/Host2.png");
    AppendEntity(&(ROOM->entities),Monster);
}
