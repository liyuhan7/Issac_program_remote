//
// Created by 24125 on 25-1-19.
//
#include "common.h"
extern int InvincibleTime;
extern bool IsRunning;
extern Room* room;
extern Player* player;
extern bool IsUpdateMap;
extern Map* NextMap;
extern Map* map;
extern Map* map1;
extern Map* map2;
extern Map* map3;
extern Entity* Boss;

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

void DetectRoom()
{
    DetectPlayer();
    DetectEntity();
    DetectBonus();
    DetectDoorSituation();
}

void DetectPlayer()
{
    Entity* TargetEntity = room->entities.head;
    while (TargetEntity != NULL)
    {
        Entity* temp = TargetEntity;
        TargetEntity = TargetEntity->next;
        DetectPlayerHurt(temp);
        DetectPickUpProp(temp);
    }
    if (player->PickUpPropDelay>0)player->PickUpPropDelay--;
    if (InvincibleTime == 0)player->IsInvincible = false;
}

void DetectEntity()
{
    Entity* Target = room->entities.head;
    while (Target != NULL)
    {
        if (Target->type == buffet)
        {
            Entity* BulletEntity = Target;
            Target = Target->next;
            DetectBuffet(BulletEntity);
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
        }else if (Target->type == boss)
        {
            DetectBoss();
        }
        Target = Target->next;
    }
    room->IsExistMonster = DetectExistMonster();
}

void DetectBuffet(Entity* buffet)
{
    if (JudgeCrashPlayer(buffet))
    {
        buffet->DelayTime = 0;
        RemoveEntity(&(room->entities),buffet);
        return;
    }
    Entity* entity = room->entities.head;
    while (entity != NULL)
    {
        if (entity->type == monster || entity->type == boss)
        {
            if (JudgeCrashEntity(entity,buffet) && entity->attr != buffet->attr && !entity->IsInvincible)
            {
                buffet->DelayTime = 0;
                entity->hp -= buffet->DamageValue;
            }
        }
        entity = entity->next;
    }
    if (buffet->DelayTime == 0)
    {
        RemoveEntity(&(room->entities),buffet);
        return;
    }
    buffet->DelayTime--;
}

void DetectMonster(Entity* monster)
{
    if (monster->CanShoot)
    {
        if (monster->ShootDelay>0)
        {
            monster->ShootDelay--;
        }
    }
    UpdateMonsterSurface(monster);
    if (monster->hp <= 0)
    {
        if (monster->DetailType == Mulligan)
        {
            CreateMonster(2,room,monster->x/SQUARE_SIZE,monster->y/SQUARE_SIZE);
            CreateMonster(2,room,monster->x/SQUARE_SIZE+0.5,monster->y/SQUARE_SIZE);
            CreateMonster(2,room,monster->x/SQUARE_SIZE,monster->y/SQUARE_SIZE+0.5);
            CreateMonster(2,room,monster->x/SQUARE_SIZE+0.5,monster->y/SQUARE_SIZE+0.5);
        }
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
        return;
    }
    bomb->DelayTime--;

}

Room* PlayerReachDoor()
{
    for (int i = 0;i < room->DoorNumber;i++)
    {
        if (room -> door[i]->DetailType == CommonDoor)
        {
            if (player->x == room -> door[i]->x*SQUARE_SIZE && player->y == room -> door[i]->y*SQUARE_SIZE )
            {
                return RoomOfTheDoor(room->door[i],room);
            }
        }else if (room -> door[i]->DetailType == KeyDoor)
        {
            if (player->x == room -> door[i]->x*SQUARE_SIZE && player->y == room -> door[i]->y*SQUARE_SIZE )
            {
                if (!room -> door[i]->IsOpen)
                {
                    player->KeyNumber--;
                    room ->door[i]->IsOpen = true;
                    room -> door[i]->IsReach = true;
                    room->door[i]->surface = IMG_Load("./external/image/CommonDoorOpen.png");
                    Room* tempRoom = RoomOfTheDoor(room->door[i],room);
                    for (int j = 0;j < tempRoom->DoorNumber;j++)
                    {
                        if (tempRoom -> door[j]->DetailType == KeyDoor && RoomOfTheDoor(tempRoom -> door[j],tempRoom) == room)
                        {
                            tempRoom->door[j]->IsOpen = true;
                            tempRoom -> door[j]->IsReach = true;
                            tempRoom->door[j]->surface = IMG_Load("./external/image/CommonDoorOpen.png");
                            break;
                        }
                    }
                    return tempRoom;
                }else
                {
                    return RoomOfTheDoor(room->door[i],room);
                }
            }
        }else if (room->door[i]->DetailType == GoldenDoor)
        {
            if (player->x == room -> door[i]->x*SQUARE_SIZE && player->y == room -> door[i]->y*SQUARE_SIZE )
            {
                return RoomOfTheDoor(room->door[i],room);
            }
        }else if (room -> door[i]->DetailType == StoreDoor)
        {
            if (player->x == room -> door[i]->x*SQUARE_SIZE && player->y == room -> door[i]->y*SQUARE_SIZE )
            {
                return RoomOfTheDoor(room->door[i],room);
            }
        }else if (room -> door[i]->DetailType == CurseDoor)
        {
            if (player->x == room -> door[i]->x*SQUARE_SIZE && player->y == room -> door[i]->y*SQUARE_SIZE )
            {
                if (!player->IsInvincible)
                {
                    PlayerHurt(1);
                }
                return RoomOfTheDoor(room->door[i],room);
            }
        }else if (room -> door[i]->DetailType == BossDoor)
        {
            if (player->x == room -> door[i]->x*SQUARE_SIZE && player->y == room -> door[i]->y*SQUARE_SIZE )
            {
                Room* tempRoom = RoomOfTheDoor(room->door[i],room);
                if (tempRoom->entities.head->type == boss)
                {
                    Boss = tempRoom->entities.head;
                }
                return tempRoom;
            }
        }else if (room -> door[i]->DetailType == HideDoor)
        {
            if (player->x == room -> door[i]->x*SQUARE_SIZE && player->y == room -> door[i]->y*SQUARE_SIZE )
            {
                return RoomOfTheDoor(room->door[i],room);
            }
        }else if (room -> door[i]->DetailType == Portal)
        {
            int cx = player->x+player->w/2;
            int cy = player->y+player->h/2;
            if (cx > room -> door[i]->x*SQUARE_SIZE+SQUARE_SIZE/5 &&  cx < room -> door[i]->x*SQUARE_SIZE+SQUARE_SIZE/5*4 && cy > room -> door[i]->y*SQUARE_SIZE+SQUARE_SIZE/5 && cy < room -> door[i]->y*SQUARE_SIZE+SQUARE_SIZE/5*4)
            {
                IsUpdateMap = true;
                if (map == map1)
                {
                    NextMap = map2;
                }else if (map == map2)
                {
                    NextMap = map3;
                }else if (map == map3)
                {
                    NextMap = NULL;
                }
                return NULL;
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
        if (entity->type == monster || entity->type == boss)return true;
        entity = entity->next;
    }
    return false;
}

bool JudgeCrashPlayer(Entity* b)
{
    if (player->x < b->x + b->w/2 && player->x + player->w > b->x + b->w/2 && player->y < b->y + b->h/2 && player->y + player->h > b->y + b->h/2) {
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
    if (target->CanFly)return true;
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
        if (room->door[i]->DetailType == CommonDoor)
        {
            if (!room->IsExistMonster && !room->door[i]->IsOpen)
            {
                room->door[i]->surface = IMG_Load("./external/image/CommonDoorOpen.png");
                room->door[i]->IsReach = true;
                room->door[i]->IsOpen = true;
            }
        }else if (room->door[i]->DetailType == KeyDoor)
        {
            if (!room->IsExistMonster && !room->door[i]->IsOpen)
            {
                if (player->KeyNumber)
                {
                    room->door[i]->IsReach = true;
                }
            }
        }else if (room->door[i]->DetailType == GoldenDoor)
        {
            if (!room->IsExistMonster && !room->door[i]->IsOpen)
            {
                room->door[i]->surface = IMG_Load("./external/image/GoldenDoorOpen.png");
                room->door[i]->IsReach = true;
                room->door[i]->IsOpen = true;
            }
        }else if (room->door[i]->DetailType == StoreDoor)
        {
            if (!room->IsExistMonster && !room->door[i]->IsOpen)
            {
                room->door[i]->surface = IMG_Load("./external/image/StoreDoorOpen.png");
                room->door[i]->IsReach = true;
                room->door[i]->IsOpen = true;
            }
        }else if (room->door[i]->DetailType == CurseDoor)
        {
            if (!room->IsExistMonster && !room->door[i]->IsOpen)
            {
                room->door[i]->surface = IMG_Load("./external/image/CurseDoorOpen.png");
                room->door[i]->IsReach = true;
                room->door[i]->IsOpen = true;
            }
        }else if (room->door[i]->DetailType == BossDoor)
        {
            if (!room->IsExistMonster && !room->door[i]->IsOpen)
            {
                room->door[i]->surface = IMG_Load("./external/image/BossDoorOpen.png");
                room->door[i]->IsReach = true;
                room->door[i]->IsOpen = true;
            }
        }else if (room->door[i]->DetailType == Portal)
        {
            if (!room->IsExistMonster && !room->door[i]->IsOpen)
            {
                room->door[i]->surface = IMG_Load("./external/image/Portal.png");
                room->door[i]->IsOpen = true;
            }
        }
    }
}

bool DetectPlayerHurt(Entity* TargetEntity)
{
    if (JudgeCrashPlayer(TargetEntity) && TargetEntity->CanHurt && player->attr != TargetEntity->attr && !TargetEntity->IsInvincible)
    {
        if (!player->IsInvincible)
        {
            PlayerHurt(TargetEntity->DamageValue);
            return true;
        }
    }
    return false;
}

void DetectPickUpProp(Entity* TargetEntity)
{
    if (TargetEntity->type != prop)return;
    if (!JudgePickUpProp(TargetEntity))return;
    if (room->type == StoreRoom && player->Money < TargetEntity->ConditionValue)return;
    switch (TargetEntity->DetailType)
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
    case BlackHeart:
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
    case CommonBox:
        CreateProp(rand() % (KindsOfPassiveProp-1),room,TargetEntity->x/SQUARE_SIZE,TargetEntity->y/SQUARE_SIZE);
        break;
    }
    player->Money -= TargetEntity->ConditionValue;
    player->PickUpPropDelay = 40;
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

Room* RoomOfTheDoor(Square* door,Room* ROOM)
{
    if (door->x == 0)
    {
        return ROOM->L;
    }
    if (door->x == ROOM->RoomWidth-1)
    {
        return ROOM->R;
    }
    if (door->y == 0)
    {
        return ROOM->U;
    }
    if (door->y == ROOM->RoomHeight-1)
    {
        return ROOM->D;
    }
    return NULL;
}

void DetectBonus()
{
    if (room->bonus && !room->IsExistMonster)
    {
        CreateProp((rand()%KindsOfPassiveProp-1),room,room->RoomWidth/2,room->RoomHeight/2);
        room->bonus = false;
    }
}

bool JudgePickUpProp(Entity* prop)
{
    if (prop->x+prop->w/2 > player->x && prop->x+prop->w/2 < player->x +player->w && prop->y+prop->h/2 > player->y && prop->y+prop->h/2 < player->y +player->h && !player->PickUpPropDelay) {
            return true;
    }
    return false;
}

void UpdateMonsterSurface(Entity* monster)
{
    if (monster->SurfaceSituation == 1)
    {
        monster->surface = monster->surface1;
        monster->SurfaceSituation = 2;
    }else if (monster->SurfaceSituation == 2)
    {
        monster->surface = monster->surface2;
        monster->SurfaceSituation = 1;
    }
}