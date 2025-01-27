//
// Created by 24125 on 25-1-19.
//
#include "common.h"
#include <math.h>

extern Room* room;
extern Player* player;
extern bool IsUpdateRoom;
extern Room* NextRoom;

void MoveEntity(Entity* target)
{
    if (target->type == buffet )
    {
        MoveBullet(target);
    }else if (target->type == monster)
    {
        MoveMonster(target);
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
            }
        }
        player->x += player->vx;
        player->y += player->vy;
        if (!JudgeLocationValidPlayer())
        {
            player->x -= player->vx;
            player->y -= player->vy;
        }
        NextRoom = PlayerReachDoor();
        if (NextRoom != NULL)
        {
            if (NextRoom == room->U)
            {
                player->x = room->U->RoomWidth/2*SQUARE_SIZE;
                player->y = (room->U->RoomHeight-2)*SQUARE_SIZE;
            }else if (NextRoom == room->D)
            {
                player->x = room->D->RoomWidth/2*SQUARE_SIZE;
                player->y = SQUARE_SIZE;
            }else if (NextRoom == room->R)
            {
                player->x = SQUARE_SIZE;
                player->y = (room->R->RoomHeight/2)*SQUARE_SIZE;
            }else if (NextRoom == room->L)
            {
                player->x = (room->L->RoomWidth-2)*SQUARE_SIZE;
                player->y = (room->L->RoomHeight/2)*SQUARE_SIZE;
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
    if (JudgeMonsterRange(monster))
    {
        if (monster->DetailType == FrowningGaper)
        {
            monster->MoveSpeed = 4;
            monster->surface1 = IMG_Load("./external/image/FrowningGaper1.png");
            monster->surface2 = IMG_Load("./external/image/FrowningGaper2.png");
        }
        if (monster->MoveWay == Straight)
        {
            double dx = player->x - monster->x;
            double dy = player->y - monster->y;
            double length = sqrt(dx * dx + dy * dy);
            if (length > 0) {
                if (monster->DetailType != Mulligan)
                {
                    monster->vx = (dx / length) * monster->MoveSpeed;
                    monster->vy = (dy / length) * monster->MoveSpeed;
                }else
                {
                    monster->vx = -(dx / length) * monster->MoveSpeed;
                    monster->vy = -(dy / length) * monster->MoveSpeed;
                }
            }
        }
        if (monster->CanShoot && monster->ShootDelay == 0)
        {
            CreateBuffetMonster(monster,CommonBuffetHostile);
            monster->ShootDelay = monster->ShootSpeed;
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
    monster->x += monster->vx;
    monster->y += monster->vy;
    if (!JudgeLocationValidEntity(monster))
    {
        monster->x -= monster->vx;
        monster->y -= monster->vy;
    }
    monster->vx = 0;
    monster->vy = 0;
}

void RandomMove(Entity* monster)
{
    if (monster->MoveDelay > 0)
    {
        monster->MoveDelay--;
        return;
    }
    monster->MoveDelay= 5;
    if (rand() % 2 == 0)
    {
        monster->vx = (rand() % 2)*4;
    }else
    {
        monster->vx = -(rand() % 2)*4;
    }
    if (rand() % 2 == 0)
    {
        monster->vy = (rand() % 2)*4;
    }else
    {
        monster->vy = -(rand() % 2)*4;
    }
}