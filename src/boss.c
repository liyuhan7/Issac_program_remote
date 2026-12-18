//
// Created by 24125 on 25-1-27.
//

#include "common.h"
#include <math.h>

Entity* Boss;

void CreateBoss(BossType type,Room* ROOM)
{
	switch (type)
	{
		case Monstro:
          CreateMonstro(ROOM);
          break;
		case FlyDuke:
			CreateFlyDuke(ROOM);
			break;
		case Gurdy:
			CreateGurdy(ROOM);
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
	BOSS->surface = AssetLoadSurface("./external/image/Monstro.png");
	BOSS->SurfaceSituation = 0;
	BOSS->surface0 = AssetLoadSurface("./external/image/Monstro.png");
	BOSS->surface1 = AssetLoadSurface("./external/image/Monstro1.png");
	BOSS->surface2 = AssetLoadSurface("./external/image/Monstro2.png");
	BOSS->surface3 = AssetLoadSurface("./external/image/Monstro3.png");
	AppendEntity(&ROOM->entities, BOSS);
}

void CreateFlyDuke(Room* ROOM)
{
	Entity* BOSS = (Entity*)calloc(1, sizeof(Entity));
	BOSS->type = boss;
	BOSS->DetailType = FlyDuke;
	BOSS->attr = hostile;
	BOSS->x = ROOM->RoomWidth/2*SQUARE_SIZE;
	BOSS->y = ROOM->RoomHeight/2*SQUARE_SIZE;
	BOSS->w = 2*SQUARE_SIZE;
	BOSS->h = 2*SQUARE_SIZE;
	BOSS->IsMoveable = true;
	BOSS->MoveWay = Straight;
	BOSS->MoveDelay = FPS;
	BOSS->CanFly = true;
	BOSS->hp = 100;
	BOSS->hp_max = 100;
	BOSS->CanHurt = true;
	BOSS->DamageValue = 1;
	BOSS->SkillDelay = 0;
	BOSS->surface = AssetLoadSurface("./external/image/FlyDuke1.png");
	BOSS->SurfaceSituation = 1;
	BOSS->surface1 = AssetLoadSurface("./external/image/FlyDuke1.png");
	BOSS->surface2 = AssetLoadSurface("./external/image/FlyDuke2.png");
	AppendEntity(&ROOM->entities, BOSS);
}

void CreateGurdy(Room* ROOM)
{
	Entity* BOSS = (Entity*)calloc(1, sizeof(Entity));
	BOSS->type = boss;
	BOSS->DetailType = Gurdy;
	BOSS->attr = hostile;
	BOSS->x = 5*SQUARE_SIZE+SQUARE_SIZE/2;
	BOSS->y = 3*SQUARE_SIZE;
	BOSS->w = 4*SQUARE_SIZE;
	BOSS->h = 4*SQUARE_SIZE;
	BOSS->hp = 200;
	BOSS->hp_max = 200;
	BOSS->CanShoot = true;
	BOSS->ShootSpeed = 2*FPS;
	BOSS->ShootDelay = 2*FPS;
	BOSS->CanHurt = true;
	BOSS->DamageValue = 1;
	BOSS->SkillDelay = 3*FPS;
	BOSS->surface = AssetLoadSurface("./external/image/Gurdy1.png");
	BOSS->SurfaceSituation = 1;
	BOSS->surface0 = AssetLoadSurface("./external/image/Gurdy0.png");
	BOSS->surface1 = AssetLoadSurface("./external/image/Gurdy1.png");
	BOSS->surface2 = AssetLoadSurface("./external/image/Gurdy2.png");
	AppendEntity(&ROOM->entities, BOSS);
}

void DoBoss()
{
	if (Boss->IsMoveable && Boss->MoveDelay == 0)
	{
		MoveBoss();
	}else if (Boss -> CanShoot && Boss->ShootDelay == 0)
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
		if (Boss->DetailType != FlyDuke)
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
		}else
		{
			if (Boss->vx == 0 && Boss->vy == 0 && Boss->DelayTime == 0)
			{
				if (rand() % 2 == 0)
				{
					Boss->vx = (rand() % 2);
				}else
				{
					Boss->vx = -(rand() % 2);
				}
				if (rand() % 2 == 0)
				{
					Boss->vy = (rand() % 2);
				}else
				{
					Boss->vy = -(rand() % 2);
				}
				Boss->DelayTime = 50;
			}else if (Boss->DelayTime > 0)
			{
				Boss->x += Boss->vx;
				Boss->y += Boss->vy;
				if (!JudgeLocationValidEntity(Boss))
				{
					Boss->x -= Boss->vx;
					Boss->y -= Boss->vy;
				}
			}else if (Boss->DelayTime == 0)
			{
				Boss->vx = 0;
				Boss->vy = 0;
				Boss->MoveDelay = FPS;
			}
		}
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
				if (!JudgeCrashPlayer(Boss))
				{
					double dx = player->x - Boss->x;
					double dy = player->y - Boss->y;
					double length = sqrt(dx * dx + dy * dy);
					if (length > 0)
					{
						Boss->x += (dx / length) * Boss->MoveSpeed;
						Boss->y += (dy / length) * Boss->MoveSpeed;
					}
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
			CreateBossBuffet(0);
		}else if (Boss->SurfaceSituation == 1 && Boss->DelayTime == 0)
		{
			Boss->SurfaceSituation = 0;
			Boss->surface = Boss->surface0;
			Boss->ShootDelay = Boss->ShootSpeed;
		}
	}else if (Boss->DetailType == Gurdy)
	{
		if (Boss->DelayTime == 0 && Boss->SurfaceSituation != 0)
		{
			Boss->DelayTime = 20;
			Boss->surface = Boss->surface0;
			Boss->SurfaceSituation = 0;
		}else if (Boss->DelayTime > 1)
		{
			Boss->DelayTime--;
		}else if (Boss->DelayTime == 1 && Boss->SurfaceSituation == 0)
		{
			Boss->DelayTime = 10;
			Boss->SurfaceSituation = -1;
			CreateBossBuffet(0);
		}else if (Boss->DelayTime == 1 && Boss->SurfaceSituation == -1)
		{
			Boss->DelayTime = 0;
			Boss->SurfaceSituation = 1;
			Boss->surface = Boss->surface1;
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
			CreateBossBuffet(1);
			Boss->SkillDelay = 10*FPS;
		}
	}else if (Boss->DetailType == FlyDuke)
	{
		for (int i = 0;i < 8 ; i++)
		{
			Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
			Monster->type = monster;
			Monster->DetailType = RedFly;
			Monster->attr = hostile;
			Monster->x = Boss->x+i*10;
			Monster->y = Boss->y;
			Monster->w = SQUARE_SIZE;
			Monster->h = SQUARE_SIZE;
			Monster->facing = C;
			Monster->IsMoveable = true;
			if (rand() % 3)
			{
				Monster->MoveWay = Round;
				Monster->MoveSpeed = 20;
				Monster->MoveDelay = 20;
				Monster->angle = i*45;
				Monster->radius = SQUARE_SIZE*3/2;
			}else
			{
				Monster->MoveWay = Straight;
				Monster->MoveSpeed = 3;
				Monster->MoveDelay = 5;
			}
			Monster->IsLive = true;
			Monster->hp_max = 2;
			Monster->hp = 2;
			Monster->CanHurt = true;
			Monster->DamageValue = 1;
			Monster->DetectWay = Round;
			Monster->DetectRange = 2000;
			Monster->CanFly = true;
			Monster->surface = AssetLoadSurface("./external/image/RedFly1.png");
			Monster->SurfaceSituation = 1;
			Monster->surface1 = AssetLoadSurface("./external/image/RedFly1.png");
			Monster->surface2 = AssetLoadSurface("./external/image/RedFly2.png");
			AppendEntity(&(room->entities),Monster);
		}
		int count = 0;
		Entity* entity = room->entities.head;
		while (entity != NULL)
		{
			if (entity->type == monster && entity->DetailType == RedFly)
			{
				count++;
			}
			entity = entity->next;
		}
		if (count > 8)
		{
			entity = room->entities.head;
			while (entity != NULL)
			{
				if (entity->type == monster && entity->DetailType == RedFly)
				{
					entity->MoveWay = Straight;
					entity->MoveSpeed = 3;
				}
				entity = entity->next;
			}
		}
		Boss->SkillDelay = 3*FPS;
	}else if (Boss->DetailType == Gurdy)
	{
		if (Boss->DelayTime == 0)
		{
			Boss->surface = Boss->surface0;
			Boss->SurfaceSituation = 0;
			Boss->DelayTime = 20;
		}else if (Boss->DelayTime > 1)
		{
			Boss->DelayTime--;
		}else if (Boss->DelayTime == 1)
		{
			Boss->surface = Boss->surface1;
			Boss->SurfaceSituation = 1;
			Boss->DelayTime = 0;
			Boss->SkillDelay = 3*FPS;
			int temp = rand() % 3;
			if (temp == 0)
			{
				CreateBoil(room,Boss->x/SQUARE_SIZE,(Boss->y+Boss->h)/SQUARE_SIZE);
				CreateBoil(room,Boss->x/SQUARE_SIZE+4,(Boss->y+Boss->h)/SQUARE_SIZE);
			}else if (temp == 1)
			{
				CreatePooter(room,Boss->x/SQUARE_SIZE-1,Boss->y/SQUARE_SIZE);
				CreatePooter(room,(Boss->x+Boss->w)/SQUARE_SIZE,Boss->y/SQUARE_SIZE);
			}else if (temp == 2)
			{
				for (int i = 0;i < 4 ; i++)
				{
					Entity* Monster = (Entity*)calloc(1,sizeof(Entity));
					Monster->type = monster;
					Monster->DetailType = RedFly;
					Monster->attr = hostile;
					Monster->x = Boss->x+i*SQUARE_SIZE;
					Monster->y = Boss->y-SQUARE_SIZE;
					Monster->w = SQUARE_SIZE;
					Monster->h = SQUARE_SIZE;
					Monster->facing = C;
					Monster->IsMoveable = true;
					Monster->MoveWay = Straight;
					Monster->MoveSpeed = 4;
					Monster->MoveDelay = 5;
					Monster->IsLive = true;
					Monster->hp_max = 4;
					Monster->hp = 4;
					Monster->CanHurt = true;
					Monster->DamageValue = 1;
					Monster->DetectWay = Round;
					Monster->DetectRange = 2000;
					Monster->CanFly = true;
					Monster->surface = AssetLoadSurface("./external/image/RedFly1.png");
					Monster->SurfaceSituation = 1;
					Monster->surface1 = AssetLoadSurface("./external/image/RedFly1.png");
					Monster->surface2 = AssetLoadSurface("./external/image/RedFly2.png");
					AppendEntity(&(room->entities),Monster);
				}
			}
		}
	}
}

void DetectBoss()
{
	if ((Boss->DetailType == FlyDuke || Boss->DetailType == Gurdy) && Boss->DelayTime == 0)UpdateMonsterSurface(Boss);
	if (Boss->DelayTime > 0)Boss->DelayTime--;
	if (Boss->InvincibleTime > 0)Boss->InvincibleTime--;
	if (Boss->InvincibleTime == 0)Boss->IsInvincible = false;
	if (Boss->DelayTime != 0)return;
	if (Boss->IsMoveable && Boss->MoveDelay > 0)Boss->MoveDelay--;
	if (Boss->CanShoot && Boss->ShootDelay > 0)Boss->ShootDelay--;
	if (Boss->SkillDelay > 0)Boss->SkillDelay--;
}

void CreateBossBuffet(int type)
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
			if (Boss->DetailType == Gurdy)Boss->surface = AssetLoadSurface("./external/image/GurdyR.png");
			CreateBuffetBoss(1,-1);
			CreateBuffetBoss(1,1);
			CreateBuffetBoss(1,0);
			CreateBuffetBoss(sqrt(3)/2,0.5);
			CreateBuffetBoss(sqrt(3)/2,-0.5);
		}else if (cos <= 0 && sin >= -sqrt(2)/2 && sin <= sqrt(2)/2)//L
		{
			if (Boss->DetailType == Gurdy)Boss->surface = AssetLoadSurface("./external/image/GurdyL.png");
			CreateBuffetBoss(-1,-1);
			CreateBuffetBoss(-1,1);
			CreateBuffetBoss(-1,0);
			CreateBuffetBoss(-sqrt(3)/2,0.5);
			CreateBuffetBoss(-sqrt(3)/2,-0.5);
		}else if (sin <= 0 && cos >= -sqrt(2)/2 && cos <= sqrt(2)/2)//U
		{
			if (Boss->DetailType == Gurdy)Boss->surface = AssetLoadSurface("./external/image/GurdyU.png");
			CreateBuffetBoss(1,-1);
			CreateBuffetBoss(-1,-1);
			CreateBuffetBoss(0,-1);
			CreateBuffetBoss(-0.5,-sqrt(3)/2);
			CreateBuffetBoss(0.5,-sqrt(3)/2);
		}else if (sin >= 0 && cos >= -sqrt(2)/2 && cos <= sqrt(2)/2)//D
		{
			if (Boss->DetailType == Gurdy)Boss->surface = AssetLoadSurface("./external/image/GurdyD.png");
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
	Buffet->w = SQUARE_SIZE/5*2;
	Buffet->h = SQUARE_SIZE/5*2;
	Buffet->MoveSpeed = MONSTER_BUFFET_SPEED;
	Buffet->vx = vx*Buffet->MoveSpeed;
	Buffet->vy = vy*Buffet->MoveSpeed;
	Buffet->MoveWay = Straight;
	Buffet->IsMoveable = true;
	Buffet->IsTemporary = true;
	Buffet->DelayTime = 60;
	Buffet->CanHurt = true;
	Buffet->DamageValue = Boss->DamageValue;
	Buffet->surface = AssetLoadSurface("./external/image/CommonBuffetHostile.png");
	AppendEntity(&(room->entities),Buffet);
}