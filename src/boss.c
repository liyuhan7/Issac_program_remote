//
// Created by 24125 on 25-1-27.
//

#include "common.h"
#include <math.h>

extern Player* player;
Entity* Boss;
extern Room* room;

void CreateBoss(BossType type,Room* ROOM)
{
	switch (type)
	{
		case Monstro:
          CreateMonstro(ROOM);
          break;
        default:
          break;
	}
}

void CreateMonstro(Room* ROOM)
{
	Entity* BOSS = (Entity*)calloc(1, sizeof(Entity));
	BOSS->type = boss;
	BOSS->DetailType = Monstro;
	BOSS->attr = hostile;
	BOSS->x = ROOM->RoomWidth/2*SQUARE_SIZE;
	BOSS->y = ROOM->RoomHeight/2*SQUARE_SIZE;
	BOSS->w = 2*SQUARE_SIZE;
	BOSS->h = 2*SQUARE_SIZE;
	BOSS->MoveWay = Jump;
	BOSS->MoveDelay = 3/2*FPS;
	BOSS->MoveSpeed = 2*SQUARE_SIZE;
	BOSS->CanShoot = true;
	BOSS->ShootSpeed = 4*FPS;
	BOSS->ShootDelay = 4*FPS;
	BOSS->hp = 150;
	BOSS->hp_max = 150;
	BOSS->CanHurt = true;
	BOSS->DamageValue = 1;
	BOSS->SkillDelay = 10*FPS;
	BOSS->surface = IMG_Load("./external/image/Monstro.png");
	BOSS->SurfaceSituation = 0;
	BOSS->surface0 = IMG_Load("./external/image/Monstro.png");
	BOSS->surface1 = IMG_Load("./external/image/Monstro1.png");
	BOSS->surface2 = IMG_Load("./external/image/Monstro2.png");
	BOSS->surface3 = IMG_Load("./external/image/Monstro3.png");
	AppendEntity(&ROOM->entities, BOSS);
	Boss = BOSS;
}

void DoBoss()
{
	if (Boss->MoveDelay == 0)
	{
		MoveBoss();
	}
}

void MoveBoss()
{
	if (Boss->MoveWay == Straight)
	{
		double dx = player->x - Boss->x;
		double dy = player->y - Boss->y;
		double length = sqrt(dx * dx + dy * dy);
		if (length > 0)
		{
			Boss->vx = -(dx / length) * Boss->MoveSpeed;
			Boss->vy = -(dy / length) * Boss->MoveSpeed;
		}
		Boss->x += Boss->vx;
		Boss->y += Boss->vy;
		if (!JudgeLocationValidEntity(Boss))
		{
			Boss->x -= Boss->vx;
			Boss->y -= Boss->vy;
		}
		Boss->vx = 0;
		Boss->vy = 0;
	}else if (Boss->MoveWay == Jump)
	{
		if (Boss->SurfaceSituation == 0 && Boss->DelayTime == 0)
		{
			Boss->DelayTime = 10;
			Boss->SurfaceSituation = 1;
			Boss->surface = Boss->surface1;
		}else if (Boss->SurfaceSituation == 1 && Boss->DelayTime == 0)
		{
			Boss->DelayTime = 10;
			Boss->SurfaceSituation = 2;
			Boss->surface = Boss->surface2;
		}else if (Boss->SurfaceSituation == 2 && Boss->DelayTime == 0)
		{
			double dx = player->x - Boss->x;
			double dy = player->y - Boss->y;
			double length = sqrt(dx * dx + dy * dy);
			if (length > 0)
			{
				Boss->x += (dx / length) * Boss->MoveSpeed;
				Boss->y += (dy / length) * Boss->MoveSpeed;
			}
			Boss->DelayTime = 10;
			Boss->SurfaceSituation = 3;
			Boss->surface = Boss->surface3;
		}else if (Boss->SurfaceSituation == 3 && Boss->DelayTime == 0)
		{
			double dx = player->x - Boss->x;
			double dy = player->y - Boss->y;
			double length = sqrt(dx * dx + dy * dy);
			if (length > 0)
			{
				Boss->x += (dx / length) * Boss->MoveSpeed;
				Boss->y += (dy / length) * Boss->MoveSpeed;
			}
			Boss->SurfaceSituation = 0;
			Boss->surface = Boss->surface0;
			Boss->MoveDelay = 3/2*FPS;
		}
	}
}

void DetectBoss()
{
	if (Boss->DelayTime > 0)
	{
		Boss->DelayTime--;
	}
	if (Boss->hp <= 0)
	{
		RemoveEntity(&room->entities,Boss);
	}
	if (Boss->SurfaceSituation != 0)return;
	if (Boss->MoveDelay > 0)Boss->MoveDelay--;
	if (Boss->ShootDelay > 0)Boss->ShootDelay--;
	if (Boss->SkillDelay > 0)Boss->SkillDelay--;
}