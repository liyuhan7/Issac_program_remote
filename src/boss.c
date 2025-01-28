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
	BOSS->MoveDelay = 2*FPS;
	BOSS->MoveSpeed = 2*SQUARE_SIZE;
	BOSS->CanShoot = true;
	BOSS->ShootSpeed = 5*FPS;
	BOSS->ShootDelay = 5*FPS;
	BOSS->hp = 150;
	BOSS->hp_max = 150;
	BOSS->CanHurt = true;
	BOSS->DamageValue = 1;
	BOSS->SkillDelay = 7*FPS;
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
	}else if (Boss->ShootDelay == 0)
	{
		ShootBoss();
	}else if (Boss->SkillDelay == 0)
	{
		SkillBoss();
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
		if (Boss->DetailType == Monstro)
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
				Boss->MoveDelay = 2*FPS;
			}
		}
	}
}

void ShootBoss()
{
	if (Boss->DetailType == Monstro)
	{
		if (Boss->SurfaceSituation == 0 && Boss->DelayTime == 0)
		{
			Boss->DelayTime = 10;
			Boss->SurfaceSituation = 1;
			Boss->surface = Boss->surface1;
			CreateBuffetMonstro(0);
		}else if (Boss->SurfaceSituation == 1 && Boss->DelayTime == 0)
		{
			Boss->SurfaceSituation = 0;
			Boss->surface = Boss->surface0;
			Boss->ShootDelay = Boss->ShootSpeed;
		}
	}
}

void SkillBoss()
{
	if (Boss->DetailType == Monstro)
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
			Boss->DelayTime = 50;
			Boss->SurfaceSituation = 3;
			Boss->IsInvincible = true;
			Boss->InvincibleTime = 50;
			Boss->surface = NULL;
		}else if (Boss->SurfaceSituation == 3 && Boss->DelayTime == 20)
		{
			if (player->x/SQUARE_SIZE > room->RoomWidth-3)
			{
				Boss->x = player->x-SQUARE_SIZE;
			}else
			{
				Boss->x = player->x;
			}
			if (player->y/SQUARE_SIZE > room->RoomHeight-3)
			{
				Boss->y = player->y-SQUARE_SIZE;
			}else
			{
				Boss->y = player->y;
			}
		}else if (Boss->SurfaceSituation == 3 && Boss->DelayTime == 0)
		{
			Boss->SurfaceSituation = 0;
			Boss->surface = Boss->surface0;
			CreateBuffetMonstro(1);
			Boss->SkillDelay = 10*FPS;
		}
	}
}

void DetectBoss()
{
	if (Boss->DelayTime > 0)Boss->DelayTime--;
	if (Boss->InvincibleTime > 0)Boss->InvincibleTime--;
	if (Boss->InvincibleTime == 0)Boss->IsInvincible = false;
	if (Boss->hp <= 0)
	{
		RemoveEntity(&room->entities,Boss);
	}
	if (Boss->SurfaceSituation != 0)return;
	if (Boss->MoveDelay > 0)Boss->MoveDelay--;
	if (Boss->ShootDelay > 0)Boss->ShootDelay--;
	if (Boss->SkillDelay > 0)Boss->SkillDelay--;
}

void CreateBuffetMonstro(int type)
{
	if (type)
	{
		CreateBuffetBoss(-1,0);
		CreateBuffetBoss(1,0);
		CreateBuffetBoss(0,-1);
		CreateBuffetBoss(0,1);
		CreateBuffetBoss(-1,1);
		CreateBuffetBoss(-1,-1);
		CreateBuffetBoss(1,1);
		CreateBuffetBoss(1,-1);
	}else
	{
		double dx = player->x - Boss->x;
		double dy = player->y - Boss->y;
		double length = sqrt(dx * dx + dy * dy);
		double cos = dx / length;
		double sin = dy / length;
		if (cos >= 0 && sin >= -sqrt(2)/2 && sin <= sqrt(2)/2)//R
		{
			CreateBuffetBoss(1,-1);
			CreateBuffetBoss(1,1);
			CreateBuffetBoss(1,0);
			CreateBuffetBoss(sqrt(3)/2,0.5);
			CreateBuffetBoss(sqrt(3)/2,-0.5);
		}else if (cos <= 0 && sin >= -sqrt(2)/2 && sin <= sqrt(2)/2)//L
		{
			CreateBuffetBoss(-1,-1);
			CreateBuffetBoss(-1,1);
			CreateBuffetBoss(-1,0);
			CreateBuffetBoss(-sqrt(3)/2,0.5);
			CreateBuffetBoss(-sqrt(3)/2,-0.5);
		}else if (sin <= 0 && cos >= -sqrt(2)/2 && cos <= sqrt(2)/2)//U
		{
			CreateBuffetBoss(1,-1);
			CreateBuffetBoss(-1,-1);
			CreateBuffetBoss(0,-1);
			CreateBuffetBoss(-0.5,-sqrt(3)/2);
			CreateBuffetBoss(0.5,-sqrt(3)/2);
		}else if (sin >= 0 && cos >= -sqrt(2)/2 && cos <= sqrt(2)/2)//D
		{
			CreateBuffetBoss(1,1);
			CreateBuffetBoss(-1,1);
			CreateBuffetBoss(0,1);
			CreateBuffetBoss(-0.5,sqrt(3)/2);
			CreateBuffetBoss(0.5,sqrt(3)/2);
		}
	}
}

void CreateBuffetBoss(double vx,double vy)
{
	Entity* Buffet = calloc(1,sizeof(Entity));
	Buffet->type = buffet;
	Buffet->DetailType = CommonBuffetHostile;
	Buffet->attr = hostile;
	Buffet->x = Boss->x+Boss->w/2;
	Buffet->y = Boss->y+Boss->h/2;
	Buffet->w = SQUARE_SIZE/5;
	Buffet->h = SQUARE_SIZE/5;
	Buffet->MoveSpeed = MONSTER_BUFFET_SPEED;
	Buffet->vx = vx*Buffet->MoveSpeed;
	Buffet->vy = vy*Buffet->MoveSpeed;
	Buffet->MoveWay = Straight;
	Buffet->IsMoveable = true;
	Buffet->IsTemporary = true;
	Buffet->DelayTime = 60;
	Buffet->CanHurt = true;
	Buffet->DamageValue = Boss->DamageValue;
	Buffet->surface = IMG_Load("./external/image/CommonBuffetHostile.png");
	AppendEntity(&(room->entities),Buffet);
}