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
    if (target->type == bullet )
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
        if (NextRoom != NULL)IsUpdateRoom = true;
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
        double dx = player->x - monster->x;
        double dy = player->y - monster->y;
        double length = sqrt(dx * dx + dy * dy);
        if (length > 0) {
            monster->vx = (dx / length) * monster->MoveSpeedLimit;
            monster->vy = (dy / length) * monster->MoveSpeedLimit;
        }
    }else
    {
        monster->vx = 0;
        monster->vy = 0;
    }
    monster->x += monster->vx;
    monster->y += monster->vy;
    if (!JudgeLocationValidEntity(monster))
    {
        monster->x -= monster->vx;
        monster->y -= monster->vy;
    }
}