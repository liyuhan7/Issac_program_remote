//
// Created by 24125 on 25-1-19.
//
#include "common.h"
#include <math.h>

extern Room* room;
extern Player* player;
extern bool IsUpdateRoom;
extern Room* NextRoom;
extern Entity* Boss;

void MoveEntity(Entity* target)
{
    if (target->type == buffet )
    {
        MoveBullet(target);
    }else if (target->type == monster)
    {
        if (target->IsMoveable && target->MoveDelay == 0)MoveMonster(target);
    }
}

void MovePlayer()
{
    if (player->vx == 0 && player->vy == 0 && player->ax == 0 &&player->ay == 0)return;
        if (player->ax == 0)
        {
            if (player->vx < 0)
            {
                player->vx += ACC_SPEED_STOP;
            }else if (player->vx > 0)
            {
                player->vx -= ACC_SPEED_STOP;
            }
        }else
        {
            if (ABS(player->vx) < player->MoveSpeedLimit)
            {
                player->vx += player->ax;
                IsLimitValue(&player->vx, player->MoveSpeedLimit);
            }
        }
        if (player->ay == 0)
        {
            if (player->vy < 0)
            {
                player->vy += ACC_SPEED_STOP;
            }else if (player->vy > 0)
            {
                player->vy -= ACC_SPEED_STOP;
            }
        }else
        {
            if (ABS(player->vy) < player->MoveSpeedLimit)
            {
                player->vy += player->ay;
                IsLimitValue(&player->vy, player->MoveSpeedLimit);
            }
        }
        player->x += player->vx;
        if (!JudgeLocationValidPlayer())
        {
            player->x -= player->vx;
        }
        player->y += player->vy;
        if (!JudgeLocationValidPlayer())
        {
            player->y -= player->vy;
        }
        NextRoom = PlayerReachDoor();
        if (NextRoom != NULL)
        {
            if (NextRoom == room->U)
            {
                player->x = room->U->RoomWidth/2*SQUARE_SIZE;
                player->y = (room->U->RoomHeight-2)*SQUARE_SIZE;
                player->vx = 0;
                player->vy = 0;
            }else if (NextRoom == room->D)
            {
                player->x = room->D->RoomWidth/2*SQUARE_SIZE;
                player->y = SQUARE_SIZE;
                player->vx = 0;
                player->vy = 0;
            }else if (NextRoom == room->R)
            {
                player->x = SQUARE_SIZE;
                player->y = (room->R->RoomHeight/2)*SQUARE_SIZE;
                player->vx = 0;
                player->vy = 0;
            }else if (NextRoom == room->L)
            {
                player->x = (room->L->RoomWidth-2)*SQUARE_SIZE;
                player->y = (room->L->RoomHeight/2)*SQUARE_SIZE;
                player->vx = 0;
                player->vy = 0;
            }
            IsUpdateRoom = true;
        }
        player->ax = 0;
        player->ay = 0;
}

void MoveBullet(Entity* target)
{
    if (target->MoveWay == Straight)
    {
        target->x += target->vx;
        target->y += target->vy;
        if (!JudgeLocationValidEntity(target))
        {
            target->DelayTime = 0;
        }
    }
}

void MoveMonster(Entity* monster)
{
    if (!monster->IsFree && JudgeMonsterRange(monster))
    {
        if (monster->DetailType == FrowningGaper)
        {
            monster->MoveSpeed = 4;
            monster->surface1 = IMG_Load("./external/image/FrowningGaper1.png");
            monster->surface2 = IMG_Load("./external/image/FrowningGaper2.png");
        }
        if (monster->MoveWay == Straight)
        {
            if (monster->DetailType == Spider || monster->DetailType == LongLegsSpider || monster->DetailType == Squirt)
            {
                if (monster->DelayTime == 0)
                {
                    double dx = player->x - monster->x;
                    double dy = player->y - monster->y;
                    double length = sqrt(dx * dx + dy * dy);
                    if (length > 0)
                    {
                        monster->vx = (dx / length) * monster->MoveSpeed;
                        monster->vy = (dy / length) * monster->MoveSpeed;
                    }
                    monster->x += monster->vx;
                    if (!JudgeLocationValidEntity(monster))
                    {
                        monster->x -= monster->vx;
                    }
                    monster->y += monster->vy;
                    if (!JudgeLocationValidEntity(monster))
                    {
                        monster->y -= monster->vy;
                    }
                    monster->DelayTime = 40;
                }else if (monster->DelayTime > 1)
                {
                    monster->DelayTime--;
                    double dx = player->x - monster->x;
                    double dy = player->y - monster->y;
                    double length = sqrt(dx * dx + dy * dy);
                    if (length > 0)
                    {
                        monster->vx = (dx / length) * monster->MoveSpeed;
                        monster->vy = (dy / length) * monster->MoveSpeed;
                    }
                    monster->x += monster->vx;
                    if (!JudgeLocationValidEntity(monster))
                    {
                        monster->x -= monster->vx;
                    }
                    monster->y += monster->vy;
                    if (!JudgeLocationValidEntity(monster))
                    {
                        monster->y -= monster->vy;
                    }
                }else if (monster->DelayTime == 1)
                {
                    monster->DelayTime = 0;
                    monster->vx = 0;
                    monster->vy = 0;
                    monster->MoveDelay = 60;
                }
            }else if (monster->DetailType == Charger)
            {
                if (monster->DelayTime == 0)
                {
                    int cx = player->x + player->w/2;
                    int cy = player->y + player->h/2;
                    if (cx > monster->x+monster->w)
                    {
                        monster->vx = monster->MoveSpeed;
                        monster->vy = 0;
                    }else if (cx < monster->x)
                    {
                        monster->vx = -monster->MoveSpeed;
                        monster->vy = 0;
                    }else if (cy > monster->y+monster->h)
                    {
                        monster->vx = 0;
                        monster->vy = monster->MoveSpeed;
                    }else if (cy < monster->y)
                    {
                        monster->vx = 0;
                        monster->vy = -monster->MoveSpeed;
                    }
                    monster->DelayTime = 80;
                }else if (monster->DelayTime > 1)
                {
                    monster->x += monster->vx;
                    if (!JudgeLocationValidEntity(monster))
                    {
                        monster->x -= monster->vx;
                    }
                    monster->y += monster->vy;
                    if (!JudgeLocationValidEntity(monster))
                    {
                        monster->y -= monster->vy;
                    }
                    monster->DelayTime--;
                }else if (monster->DelayTime == 1)
                {
                    monster->DelayTime = 0;
                    monster->vx = 0;
                    monster->vy = 0;
                    monster->MoveDelay = 60;
                }
            }else
            {
                double dx = player->x - monster->x;
                double dy = player->y - monster->y;
                double length = sqrt(dx * dx + dy * dy);
                if (length > 0) {
                    if (monster->DetailType != Mulligan && monster->DetailType != BabyLongLegs)
                    {
                        monster->vx = (dx / length) * monster->MoveSpeed;
                        monster->vy = (dy / length) * monster->MoveSpeed;
                    }else
                    {
                        monster->vx = -(dx / length) * monster->MoveSpeed;
                        monster->vy = -(dy / length) * monster->MoveSpeed;
                    }
                }
                monster->x += monster->vx;
                if (!JudgeLocationValidEntity(monster))
                {
                    monster->x -= monster->vx;
                }
                monster->y += monster->vy;
                if (!JudgeLocationValidEntity(monster))
                {
                    monster->y -= monster->vy;
                }
            }
        }else if (monster->MoveWay == Round)
        {
            if (room->type == BossRoom)
            {
                if (Boss != NULL)
                {
                    monster->angle += 20;
                    if (monster->angle >= 360)monster->angle -= 360;
                    monster->x = Boss->x+Boss->w/2+cos(monster->angle * M_PI / 180)*monster->radius;
                    monster->y = Boss->y+Boss->h/2+sin(monster->angle * M_PI / 180)*monster->radius;
                    monster->MoveDelay = monster->MoveSpeed;
                }else
                {
                    monster->MoveWay = Straight;
                    monster->MoveSpeed = 3;
                    monster->MoveDelay = 5;
                    return;
                }
            }
        }else if (monster->MoveWay == Jump)
        {
            if (monster->SurfaceSituation == 0 && monster->DelayTime == 0)
            {
                double dx = player->x - monster->x;
                double dy = player->y - monster->y;
                double length = sqrt(dx * dx + dy * dy);
                if (length > 0)
                {
                    monster->x +=  (dx / length) * monster->MoveSpeed;
                }
                if (!JudgeLocationValidEntity(monster))
                {
                    monster->x -= (dx / length) * monster->MoveSpeed;
                }
                if (length > 0)
                {
                    monster->y += (dy / length) * monster->MoveSpeed;
                }
                if (!JudgeLocationValidEntity(monster))
                {
                    monster->y -= (dy / length) * monster->MoveSpeed;
                }
                monster->surface = monster->surface2;
                monster->DelayTime = 20;
            }else if (monster->DelayTime > 1)
            {
                monster->DelayTime--;
            }else if (monster->DelayTime == 1)
            {
                double dx = player->x - monster->x;
                double dy = player->y - monster->y;
                double length = sqrt(dx * dx + dy * dy);
                if (length > 0)
                {
                    monster->x +=  (dx / length) * monster->MoveSpeed;
                }
                if (!JudgeLocationValidEntity(monster))
                {
                    monster->x -= (dx / length) * monster->MoveSpeed;
                }
                if (length > 0)
                {
                    monster->y += (dy / length) * monster->MoveSpeed;
                }
                if (!JudgeLocationValidEntity(monster))
                {
                    monster->y -= (dy / length) * monster->MoveSpeed;
                }
                monster->surface = monster->surface1;
                monster->DelayTime = 0;
                monster->MoveDelay = 90;
            }
        }
        if (monster->CanShoot && monster->ShootDelay == 0)
        {
            double dx = player->x - monster->x;
            double dy = player->y - monster->y;
            double length = sqrt(dx * dx + dy * dy);
            if (length > 0)
            {
                CreateBuffetMonster1(monster,dx/length*2,dy/length*2);
            }
            monster->ShootDelay = monster->ShootSpeed;
        }
        if (monster->DetailType != Charger)
        {
            monster->vx = 0;
            monster->vy = 0;
        }
    }else
    {
        if (monster->DetailType == FrowningGaper)
        {
            monster->MoveSpeed = 3;
            monster->surface1 = IMG_Load("./external/image/Gaper1.png");
            monster->surface2 = IMG_Load("./external/image/Gaper2.png");
        }
        RandomMove(monster);
    }
}

void RandomMove(Entity* monster)
{
    if (monster->MoveWay == Straight)
    {
        if (monster->vx == 0 && monster->vy == 0 && monster->DelayTime == 0)
        {
            if (monster->DetailType != Maggot  &&  monster->DetailType != Charger)
            {
                if (rand() % 2 == 0)
                {
                    monster->vx = (rand() % 2);
                }else
                {
                    monster->vx = -(rand() % 2);
                }
                if (rand() % 2 == 0)
                {
                    monster->vy = (rand() % 2);
                }else
                {
                    monster->vy = -(rand() % 2);
                }
            }else
            {
                int temp = rand() % 4;
                if (temp == 0)
                {
                    monster->vx = 1;
                    monster->vy = 0;
                }else if (temp == 1)
                {
                    monster->vx = 0;
                    monster->vy = 1;
                }else if (temp == 2)
                {
                    monster->vx = 0;
                    monster->vy = -1;
                }else if (temp == 3)
                {
                    monster->vx = -1;
                    monster->vy = 0;
                }
            }
            monster->DelayTime = 50;
        }else if (monster->DelayTime > 0)
        {
            monster->x += monster->vx;
            if (!JudgeLocationValidEntity(monster))
            {
                monster->x -= monster->vx;
            }
            monster->y += monster->vy;
            if (!JudgeLocationValidEntity(monster))
            {
                monster->y -= monster->vy;
            }
            monster->DelayTime--;
        }else if (monster->DelayTime == 0)
        {
            monster->vx = 0;
            monster->vy = 0;
            monster->MoveDelay = 5;
            if (monster->DetailType == Clotty)
            {
                CreateBuffetMonster(monster,CommonBuffetHostile,1,0);
                CreateBuffetMonster(monster,CommonBuffetHostile,-1,0);
                CreateBuffetMonster(monster,CommonBuffetHostile,0,1);
                CreateBuffetMonster(monster,CommonBuffetHostile,0,-1);
            }
            if (monster->DetailType == LongLegsSpider && rand() % 4 == 0)
            {
                CreateBuffetMonster(monster,CommonBuffetHostile,1,0);
                CreateBuffetMonster(monster,CommonBuffetHostile,-1,0);
                CreateBuffetMonster(monster,CommonBuffetHostile,0,1);
                CreateBuffetMonster(monster,CommonBuffetHostile,0,-1);
            }
            if (monster->DetailType == BabyLongLegs && rand() % 10 == 0)
            {
                if (rand() % 2 == 0)
                {
                    CreateSpider(room,monster->x/SQUARE_SIZE,monster->y/SQUARE_SIZE);
                }else
                {
                    CreateSack(room,monster->x/SQUARE_SIZE,monster->y/SQUARE_SIZE);
                }
            }
        }
    }else if (monster->MoveWay == Jump)
    {
        if (monster->SurfaceSituation == 0 && monster->DelayTime == 0)
        {
            if (rand() % 2 == 0)
            {
                monster->vx = (rand() % 2);
            }else
            {
                monster->vx = -(rand() % 2);
            }
            if (rand() % 2 == 0)
            {
                monster->vy = (rand() % 2);
            }else
            {
                monster->vy = -(rand() % 2);
            }
            monster->x += monster->vx*monster->MoveSpeed;
            if (!JudgeLocationValidEntity(monster))
            {
                monster->x -= monster->vx*monster->MoveSpeed;
            }
            monster->y += monster->vy*monster->MoveSpeed;
            if (!JudgeLocationValidEntity(monster))
            {
                monster->y -= monster->vy*monster->MoveSpeed;
            }
            monster->surface = monster->surface2;
            monster->DelayTime = 20;
        }else if (monster->DelayTime > 1)
        {
            monster->DelayTime--;
        }else if (monster->DelayTime == 1)
        {
            monster->x += monster->vx*monster->MoveSpeed;
            if (!JudgeLocationValidEntity(monster))
            {
                monster->x -= monster->vx*monster->MoveSpeed;
            }
            monster->y += monster->vy*monster->MoveSpeed;
            if (!JudgeLocationValidEntity(monster))
            {
                monster->y -= monster->vy*monster->MoveSpeed;
            }
            monster->vx = 0;
            monster->vy = 0;
            monster->surface = monster->surface1;
            monster->DelayTime = 0;
            monster->MoveDelay = 90;
        }
    }
}