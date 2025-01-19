//
// Created by 24125 on 25-1-19.
//
#include "common.h"
#include <math.h>

extern Room* room;

void MoveEntity(Entity* target)
{
    if (target->type == player )
    {
        MovePlayer(target);
    }
    else if (target->type == bullet )
    {
        MoveBullet(target);
    }else if (target->type == monster)
    {
        MoveMonster(target);
    }
}

void MovePlayer(Entity* target)
{
    if (target->vx == 0 && target->vy == 0 && target->ax == 0 &&target->ay == 0)return;
    if (target->MoveWay == Straight)
    {
        if (target->ax == 0)
        {
            if (target->vx < 0)
            {
                target->vx += ACC_SPEED_STOP;
            }else if (target->vx > 0)
            {
                target->vx -= ACC_SPEED_STOP;
            }
        }else
        {
            if (ABS(target->vx) < target->MoveSpeedLimit)
            {
                target->vx += target->ax;
            }
        }
        if (target->ay == 0)
        {
            if (target->vy < 0)
            {
                target->vy += ACC_SPEED_STOP;
            }else if (target->vy > 0)
            {
                target->vy -= ACC_SPEED_STOP;
            }
        }else
        {
            if (ABS(target->vy) < target->MoveSpeedLimit)
            {
                target->vy += target->ay;
            }
        }
        target->x += target->vx;
        target->y += target->vy;
        if (!JudgeLocationValid(target))
        {
            target->x -= target->vx;
            target->y -= target->vy;
        }
        target->ax = 0;
        target->ay = 0;
    }
}

void MoveBullet(Entity* target)
{
    if (target->MoveWay == Straight)
    {
        target->x += target->vx;
        target->y += target->vy;
        if (!JudgeLocationValid(target))
        {
            target->DelayTime = 0;
        }
    }
}

void MoveMonster(Entity* monster)
{
    Entity* player = room->entities.head;
    if (JudgeMonsterRange(player,monster))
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
}