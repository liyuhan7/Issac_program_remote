//
// Created by 24125 on 25-1-19.
//
#include "common.h"
#include <math.h>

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

static int ApproachValue(int current, int target, int step)
{
    if (current < target)
    {
        current += step;
        return (current > target) ? target : current;
    }
    if (current > target)
    {
        current -= step;
        return (current < target) ? target : current;
    }
    return current;
}

static void MovePlayerAxis(int* coord, int* velocity)
{
    int delta = *velocity;
    if (delta == 0)
    {
        return;
    }

    *coord += delta;
    if (JudgeLocationValidPlayer())
    {
        return;
    }

    *coord -= delta;
    int step = (delta > 0) ? 1 : -1;
    int remaining = ABS(delta);
    while (remaining > 0)
    {
        *coord += step;
        if (!JudgeLocationValidPlayer())
        {
            *coord -= step;
            *velocity = 0;
            return;
        }
        remaining--;
    }
}

void MovePlayer()
{
    int max_speed = (player->MoveSpeedLimit * 6 + 5) / 10;
    if (max_speed < 3)
    {
        max_speed = 3;
    }

    int target_vx = player->ax * max_speed;
    int target_vy = player->ay * max_speed;
    if (player->ax != 0 && player->ay != 0)
    {
        int diag_speed = (int)lround((double)max_speed * 0.70710678);
        if (diag_speed < 2)
        {
            diag_speed = 2;
        }
        target_vx = player->ax * diag_speed;
        target_vy = player->ay * diag_speed;
    }

    int accel_x = (player->ax != 0) ? ACC_SPEED_START : ACC_SPEED_STOP;
    int accel_y = (player->ay != 0) ? ACC_SPEED_START : ACC_SPEED_STOP;
    if ((player->ax > 0 && player->vx < 0) || (player->ax < 0 && player->vx > 0))
    {
        accel_x = ACC_SPEED_START * 2;
    }
    if ((player->ay > 0 && player->vy < 0) || (player->ay < 0 && player->vy > 0))
    {
        accel_y = ACC_SPEED_START * 2;
    }

    player->vx = ApproachValue(player->vx, target_vx, accel_x);
    player->vy = ApproachValue(player->vy, target_vy, accel_y);

    MovePlayerAxis(&player->x, &player->vx);
    MovePlayerAxis(&player->y, &player->vy);

    NextRoom = PlayerReachDoor();
    if (NextRoom != NULL)
    {
        if (NextRoom == room->U)
        {
            player->x = room->U->RoomWidth / 2 * SQUARE_SIZE;
            player->y = (room->U->RoomHeight - 2) * SQUARE_SIZE;
            player->vx = 0;
            player->vy = 0;
        }
        else if (NextRoom == room->D)
        {
            player->x = room->D->RoomWidth / 2 * SQUARE_SIZE;
            player->y = SQUARE_SIZE;
            player->vx = 0;
            player->vy = 0;
        }
        else if (NextRoom == room->R)
        {
            player->x = SQUARE_SIZE;
            player->y = (room->R->RoomHeight / 2) * SQUARE_SIZE;
            player->vx = 0;
            player->vy = 0;
        }
        else if (NextRoom == room->L)
        {
            player->x = (room->L->RoomWidth - 2) * SQUARE_SIZE;
            player->y = (room->L->RoomHeight / 2) * SQUARE_SIZE;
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
            monster->surface1 = AssetLoadSurface("./external/image/FrowningGaper1.png");
            monster->surface2 = AssetLoadSurface("./external/image/FrowningGaper2.png");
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
            monster->surface1 = AssetLoadSurface("./external/image/Gaper1.png");
            monster->surface2 = AssetLoadSurface("./external/image/Gaper2.png");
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