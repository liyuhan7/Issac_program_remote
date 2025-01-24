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
        DetectPlayerHurt(TargetEntity);
        DetectPickUpProp(TargetEntity);
        TargetEntity = TargetEntity->next;
    }
    if (InvincibleTime == 0)player->IsInvincible = false;
}

void DetectEntity()
{
    DetectPlayer();
    Entity* Target = room->entities.head;
    while (Target != NULL)
    {
        if (Target->type == bullet)
        {
            Entity* BulletEntity = Target;
            Target = Target->next;
            DetectBullet(BulletEntity);
            continue;
        }else if (Target->type == monster)
        {
            Entity* MonsterEntity = Target;
            Target = Target->next;
            DetectMonster(MonsterEntity);
            continue;
        }else if (Target->type == BombEntity)
        {
            Entity* bombEntity = Target;
            Target = Target->next;
            DetectBomb(bombEntity);
            continue;
        }
        Target = Target->next;
    }
    room->IsExistMonster = DetectExistMonster();
    DetectDoorSituation();
}

void DetectBullet(Entity* bullet)
{
    if (bullet->DelayTime == 0)
    {
        RemoveEntity(&(room->entities),bullet);
        return;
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
        RemoveEntity(&room->entities,monster);
    }
}

void  DetectBomb(Entity* bomb)
{
    if (bomb->DelayTime == 5)
    {
        BombBlast(bomb);
    }else if (bomb->DelayTime == 0)
    {
        RemoveEntity(&room->entities,bomb);
    }
    bomb->DelayTime--;
}

Room* PlayerReachDoor()
{
    for (int i = 0;i < room->DoorNumber;i++)
    {
        if (room -> door[i]->type == CommonDoor)
        {
            if (player->x == room -> door[i]->x*SQUARE_SIZE && player->y == room -> door[i]->y*SQUARE_SIZE )
            {
                return RoomOfTheDoor(room->door[i]);
            }
        }else if (room -> door[i]->type == KeyDoor)
        {
            if (player->x == room -> door[i]->x*SQUARE_SIZE && player->y == room -> door[i]->y*SQUARE_SIZE )
            {
                if (!room -> door[i]->IsOpen)
                {
                    player->KeyNumber--;
                    room->door[i]->IsOpen = true;
                    room -> door[i]->IsReach = true;
                    room->door[i]->surface = IMG_Load("./external/image/CommonDoorOpen.png");
                    return RoomOfTheDoor(room->door[i]);
                }else
                {
                    return RoomOfTheDoor(room->door[i]);
                }
            }
        }
    }
    return NULL;
}

bool DetectExistMonster()
{
    Entity* entity = room->entities.head;
    while (entity != NULL)
    {
        if (entity->type == monster)return true;
        entity = entity->next;
    }
    return false;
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
    if (target->x < 0 || target->x + target->w > room->RoomWidth*SQUARE_SIZE || target->y < 0 || target->y + target->h > room->RoomHeight*SQUARE_SIZE)return false;
    if (!room->Squares[target->y/SQUARE_SIZE][target->x/SQUARE_SIZE].IsReach)return false;
    if (!room->Squares[(target->y+target->h-1)/SQUARE_SIZE][target->x/SQUARE_SIZE].IsReach)return false;
    if (!room->Squares[target->y/SQUARE_SIZE][(target->x+target->w-1)/SQUARE_SIZE].IsReach)return false;
    if (!room->Squares[(target->y+target->h-1)/SQUARE_SIZE][(target->x+target->w-1)/SQUARE_SIZE].IsReach)return false;
    return true;
}

bool JudgeLocationValidPlayer()
{
     if (player->x < 0 || player->x + player->w > room->RoomWidth*SQUARE_SIZE || player->y < 0 || player->y + player->h > room->RoomHeight*SQUARE_SIZE)return false;
    if (!room->Squares[player->y/SQUARE_SIZE][player->x/SQUARE_SIZE].IsReach)return false;
    if (!room->Squares[(player->y+player->h-1)/SQUARE_SIZE][player->x/SQUARE_SIZE].IsReach)return false;
    if (!room->Squares[player->y/SQUARE_SIZE][(player->x+player->w-1)/SQUARE_SIZE].IsReach)return false;
    if (!room->Squares[(player->y+player->h-1)/SQUARE_SIZE][(player->x+player->w-1)/SQUARE_SIZE].IsReach)return false;
    return true;
}

void DetectDoorSituation()
{
    for (int i = 0; i < room->DoorNumber; i++)
    {
        if (room->door[i]->type == CommonDoor)
        {
            if (!room->IsExistMonster && !room->door[i]->IsOpen)
            {
                room->door[i]->surface = IMG_Load("./external/image/CommonDoorOpen.png");
                room->door[i]->IsReach = true;
                room->door[i]->IsOpen = true;
            }
        }else if (room->door[i]->type == KeyDoor)
        {
            if (!room->IsExistMonster && !room->door[i]->IsOpen)
            {
                if (player->KeyNumber)
                {
                    room->door[i]->IsReach = true;
                }
            }
        }
    }
}

void DetectPlayerHurt(Entity* TargetEntity)
{
    if (JudgeCrashPlayer(TargetEntity) && TargetEntity->CanHurt && player->attr != TargetEntity->attr)
    {
        if (!player->IsInvincible)
        {
            if (TargetEntity->CanHurt)
            {
                if (player->HaveBlackHeart)
                {
                    player->BlackHeartValue -= TargetEntity->DamageValue;
                    if (player->BlackHeartValue <= 0)
                    {
                        player->HaveBlackHeart = false;
                        player->BlackHeartValue = 0;
                        BlackHeartBlast();
                    }
                }else if(player->HaveSoulHeart)
                {
                    player->SoulHeartValue -= TargetEntity->DamageValue;
                    if (player->SoulHeartValue <= 0)
                    {
                        player->HaveSoulHeart = false;
                        player->SoulHeartValue = 0;
                    }
                }else
                {
                    player->hp -= TargetEntity->DamageValue;
                }
                player->IsInvincible = true;
                InvincibleTime = 90;
                if (player->hp <= 0 && !player->HaveSoulHeart && !player->HaveBlackHeart)
                {
                    IsRunning = false;
                }
            }
        }
    }
}

void DetectPickUpProp(Entity* TargetEntity)
{
    if (TargetEntity->type != prop)return;
    if (!JudgeCrashPlayer(TargetEntity))return;
    switch (TargetEntity->PropType)
    {
    case WholeHeart:
        if (player->hp == player->hp_max)return;
        player->hp += 2;
        IsLimitValue(&player->hp,player->hp_max);
        break;
    case HalfHeart:
        if (player->hp == player->hp_max)return;
        player->hp ++;
        IsLimitValue(&player->hp,player->hp_max);
        break;
    case SoulHeart:
        if (!player->HaveSoulHeart)player->HaveSoulHeart = true;
        player->SoulHeartValue += 2;
        break;
    case BreakHeart:
        if (!player->HaveBlackHeart)player->HaveBlackHeart = true;
        player->BlackHeartValue += 2;
        break;
    case coin:
        player->Money++;
        break;
    case key:
        player->KeyNumber++;
        break;
    case BombProp:
        player->BombNumber++;
        break;
    }
    RemoveEntity(&room->entities, TargetEntity);
}

bool JudgePlayerInBombRange(Entity* bomb)
{
    int bomb_x = bomb->x-SQUARE_SIZE;
    int bomb_y = bomb->y-SQUARE_SIZE;
    int bomb_w = 3*bomb->w;
    int bomb_h = 3*bomb->h;
    if (bomb_x < player->x + player->w && bomb_x + bomb_w > player->x && bomb_y < player->y + player->h && bomb_y + bomb_h > player->y) {
        return true;
    }
    return false;
}

bool JudgeTargetInBombRange(Entity* bomb, Entity* target)
{
    int bomb_x = bomb->x-SQUARE_SIZE;
    int bomb_y = bomb->y-SQUARE_SIZE;
    int bomb_w = 3*bomb->w;
    int bomb_h = 3*bomb->h;
    if (bomb_x < target->x + target->w && bomb_x + bomb_w > target->x && bomb_y < target->y + target->h && bomb_y + bomb_h > target->y) {
        return true;
    }
    return false;
}

Room* RoomOfTheDoor(Square* door)
{
    if (door->x == 0)
    {
        player->x = (room->L->RoomWidth-2)*SQUARE_SIZE;
        player->y = (room->L->RoomHeight/2)*SQUARE_SIZE;
        return room->L;
    }
    if (door->x == room->RoomWidth-1)
    {
        player->x = SQUARE_SIZE;
        player->y = (room->R->RoomHeight/2)*SQUARE_SIZE;
        return room->R;
    }
    if (door->y == 0)
    {
        player->x = room->U->RoomWidth/2*SQUARE_SIZE;
        player->y = (room->U->RoomHeight-2)*SQUARE_SIZE;
        return room->U;
    }
    if (door->y == room->RoomHeight-1)
    {
        player->x = room->D->RoomWidth/2*SQUARE_SIZE;
        player->y = SQUARE_SIZE;
        return room->D;
    }
    return NULL;
}