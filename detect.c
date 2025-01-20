//
// Created by 24125 on 25-1-19.
//
#include "common.h"
extern int InvincibleTime;
extern bool IsRunning;
extern Room* room;
extern Player* player;

void IsLimitValue(int *value, const int limit)
{
    if (ABS(*value) < limit)return;
    if (*value > 0)
    {
        *value = limit;
    }else
    {
        *value = -limit;
    }
}

void DetectPlayer()
{
    Entity* TargetEntity = room->entities.head;
    while (TargetEntity != NULL)
    {
        if (JudgeCrashPlayer(TargetEntity) && TargetEntity->CanHurt && player->attr != TargetEntity->attr)
        {
            if (!player->IsInvincible)
            {
                if (TargetEntity->CanHurt)
                {
                    player->hp -= TargetEntity->DamageValue;
                    player->IsInvincible = true;
                    InvincibleTime = 120;
                    if (player->hp <= 0)
                    {
                        IsRunning = false;
                    }
                }
            }
        }
        TargetEntity = TargetEntity->next;
    }
    if (InvincibleTime == 0)player->IsInvincible = false;
}

void DetectEntity()
{
    DetectPlayer();
    Entity* target = room->entities.head;
    while (target != NULL)
    {

        if (target->type == bullet)DetectBullet(target);
        else if (target->type == monster)DetectMonster(target);
        target = target->next;
    }
}

void DetectBullet(Entity* bullet)
{
    if (bullet->DelayTime == 0)
    {
        RemoveEntity(&(room->entities),QueryEntity(&(room->entities),bullet->ID));
    }
    bullet->DelayTime--;
}

void DetectMonster(Entity* monster)
{
    Entity* entity = room->entities.head;
    while (entity != NULL)
    {
        if (entity->type == bullet)
        {
            if (JudgeCrashEntity(entity,monster) && entity->attr != monster->attr)
            {
                entity->DelayTime = 0;
                monster->hp -= entity->DamageValue;
            }
        }
        entity = entity->next;
    }
    if (monster->hp <= 0)
    {
        RemoveEntity(&(room->entities),QueryEntity(&(room->entities),monster->ID));
    }
}

bool JudgeCrashPlayer(Entity* b)
{
    if (player->x < b->x + b->w && player->x + player->w > b->x && player->y < b->y + b->h && player->y + player->h > b->y) {
        return true;
    }
    return false;
}

bool JudgeMonsterRange(Entity* monster)
{
    if (monster->DetectWay == Round)
    {
        if (Distance(player->x+player->w/2,player->y+player->h/2,monster->x+monster->w/2,monster->y+monster->h/2) <= monster->DetectRange) return true;
        return false;
    }
    if (monster->DetectWay == Straight)
    {
        if ((player->x < monster->x + monster->w && player->x + player->w > monster->x) || (player->y < monster->y + monster->h && player->y + player->h > monster->y)) return true;
        return false;
    }
}

bool JudgeCrashEntity(Entity* a, Entity* b)
{
    if (a->x < b->x + b->w && a->x + a->w > b->x && a->y < b->y + b->h && a->y + a->h > b->y) {
        return true;
    }
    return false;
}

bool JudgeLocationValidEntity(Entity* target)
{
    return target->x>=1*SQUARE_SIZE && target->x<=(room->RoomWidth-1)*SQUARE_SIZE-target->w && target->y>=1*SQUARE_SIZE && target->y<=(room->RoomHeight-1)*SQUARE_SIZE-target->h;
    //TODO
}