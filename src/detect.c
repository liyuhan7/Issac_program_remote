//
// Created by 24125 on 25-1-19.
//
#include <math.h>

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
extern Map* map4;
extern Entity* Boss;
extern int EndType;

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
    ChargeProp();
    DetectDoorSituation();
}

void DetectPlayer()
{
    Entity* TargetEntity = room->entities.head;
    while (TargetEntity != NULL)
    {
        Entity* temp = TargetEntity;
        TargetEntity = TargetEntity->next;
        if (DetectPlayerHurt(temp))
        {
            if (player->PlayerTrinket != NULL && player->PlayerTrinket->DetailType == SwallowCoin)
            {
                SwallowCoinEffect();
            }
        }
        DetectPickUpProp(temp);
    }
    if (player->PickUpPropDelay>0)player->PickUpPropDelay--;
    if (InvincibleTime == 0)player->IsInvincible = false;
    if (player->PlayerTrinket && player->PlayerTrinket->DetailType == MysteriousCandy)
    {
        if (rand() > 32730)
        {
            CreateShit(room,player->x/SQUARE_SIZE,player->y/SQUARE_SIZE);
        }
    }
    if (player->hp <= 0 && !player->HaveSoulHeart && !player->HaveBlackHeart)
    {
        IsRunning = false;
        EndType = 2;
    }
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
        }else if (Target->type == barrier)
        {
            Entity* BarrierEntity = Target;
            Target = Target->next;
            DetectBarrier(BarrierEntity);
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
            Target = Target->next;
            if (Boss != NULL && Boss->hp<=0)
            {
                RemoveEntity(&room->entities, Boss);
                Boss = NULL;
            }
            continue;
        }
        Target = Target->next;
    }
    room->IsExistMonster = DetectExistMonster();
}

void DetectBuffet(Entity* buffet)
{
    if (JudgeCrashPlayer(buffet) && buffet->attr != friendly)
    {
        buffet->DelayTime = 0;
        RemoveEntity(&(room->entities),buffet);
        return;
    }
    if (!IsEmptyRoom(&player->props))
    {
        Entity* temp = player->props.head;
        while (temp != NULL)
        {
            if (temp->DetailType == HaloOfFiles && JudgeCrashEntity(temp,buffet) && buffet->attr != friendly)
            {
                buffet->DelayTime = 0;
                RemoveEntity(&(room->entities),buffet);
                return;
            }
            temp = temp->next;
        }
    }
    Entity* entity = room->entities.head;
    while (entity != NULL)
    {
        if (entity->type == monster || entity->type == boss)
        {
            if (JudgeCrashEntity(entity,buffet) && entity->attr != buffet->attr)
            {
                buffet->DelayTime = 0;
                if (!entity->IsInvincible)
                {
                    entity->hp -= buffet->DamageValue;
                }
                break;
            }
        }else if (entity->type == barrier && entity->hp > 0)
        {
            if (JudgeCrashEntity(entity,buffet) && entity->attr != buffet->attr)
            {
                buffet->DelayTime = 0;
                entity->hp -= buffet->DamageValue;
                break;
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
    if (monster->IsMoveable && monster->MoveDelay > 0)
    {
        monster->MoveDelay--;
    }
    UpdateMonsterSurface(monster);
    if (monster->DetailType == Sack)
    {
        DetectSack(monster);
    }else if (monster->DetailType == Boil)
    {
        DetectBoil(monster);
    }else if (monster->DetailType == Maw)
    {
        DetectMaw(monster);
    }else if (monster->DetailType == Host)
    {
        DetectHost(monster);
    }
    Entity* entity = room->entities.head;
    while (entity != NULL)
    {
        if (entity->type == barrier && entity->CanHurt)
        {
            if (JudgeCrashEntity(entity,monster) && entity->attr != monster->attr && !entity->IsInvincible)
            {
                if (entity->DetailType == RedFire || entity->DetailType == BlueFire)
                {
                    monster->hp -= 6;
                }else if (entity->DetailType == spike)
                {
                    monster->hp -= 2;
                }
            }
        }
        entity = entity->next;
    }
    if (monster->hp <= 0)
    {
        if (monster->DetailType == Mulligan)
        {
            CreateMonster(RedFly,room,monster->x/SQUARE_SIZE,monster->y/SQUARE_SIZE);
            CreateMonster(RedFly,room,monster->x/SQUARE_SIZE+0.5,monster->y/SQUARE_SIZE);
            CreateMonster(RedFly,room,monster->x/SQUARE_SIZE,monster->y/SQUARE_SIZE+0.5);
            CreateMonster(RedFly,room,monster->x/SQUARE_SIZE+0.5,monster->y/SQUARE_SIZE+0.5);
        }else if (monster->DetailType == Squirt)
        {
            CreateDip(room,monster->x/SQUARE_SIZE,monster->y/SQUARE_SIZE);
            CreateDip(room,monster->x/SQUARE_SIZE+0.5,monster->y/SQUARE_SIZE);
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

void  DetectBarrier(Entity* barrier)
{
    if (barrier->DelayTime >0)barrier->DelayTime--;
    if (barrier->DetailType == ShopKeeper)
    {
        if (barrier->DelayTime == 0)
        {
            if (barrier->SurfaceSituation == 1)
            {
                barrier->SurfaceSituation = 2;
                barrier->surface = barrier->surface2;
                barrier->DelayTime = 5;
            }else if (barrier->SurfaceSituation == 2)
            {
                barrier->SurfaceSituation = 1;
                barrier->surface = barrier->surface1;
                barrier->DelayTime = 5;
            }
        }
    }else
    {
        if (barrier->DelayTime == 0)
        {
            if (barrier->SurfaceSituation == 1)
            {
                barrier->SurfaceSituation = 2;
                barrier->surface = barrier->surface2;
                barrier->DelayTime = 5;
            }else if (barrier->SurfaceSituation == 2)
            {
                barrier->SurfaceSituation = 3;
                barrier->surface = barrier->surface3;
                barrier->DelayTime = 5;
            }else if (barrier->SurfaceSituation == 3)
            {
                barrier->SurfaceSituation = 1;
                barrier->surface = barrier->surface1;
                barrier->DelayTime = 5;
            }
        }
    }
    if (barrier->DetailType == shit)
    {
        if (barrier->hp == 2)
        {
            barrier->surface = barrier->surface1;
        }else if (barrier->hp == 1)
        {
            barrier->surface = barrier->surface2;
        }else if (barrier->hp <= 0)
        {
            int temp = rand() % 100;
            if (temp > 90 && temp < 97)
            {
                CreateCoin(room,barrier->x/SQUARE_SIZE,barrier->y/SQUARE_SIZE);
            }else if (temp >= 97 && temp < 100)
            {
                CreateHalfHeart(room,barrier->x/SQUARE_SIZE,barrier->y/SQUARE_SIZE);
            }
            RemoveEntity(&room->entities,barrier);
            return;
        }
    }
    if (barrier->DetailType == RedFire && barrier->hp <= 0)
    {
        if (barrier->DelayTime == -1)return;
        barrier->surface = barrier->surface0;
        barrier->SurfaceSituation = 0;
        barrier->CanHurt = false;
        barrier->DamageValue = 0;
        int temp = rand() % 100;
        if (temp > 90 && temp < 97)
        {
            CreateCoin(room,barrier->x/SQUARE_SIZE,barrier->y/SQUARE_SIZE);
        }else if (temp >= 97 && temp < 100)
        {
            CreateHalfHeart(room,barrier->x/SQUARE_SIZE,barrier->y/SQUARE_SIZE);
        }
        barrier->DelayTime = -1;
    }
}

Room* PlayerReachDoor()
{
    for (int i = 0;i < room->DoorNumber;i++)
    {
        if (room -> door[i]->DetailType == CommonDoor)
        {
            if (JudgeIsReachDoor(room->door[i]))
            {
                return RoomOfTheDoor(room->door[i],room);
            }
        }else if (room -> door[i]->DetailType == KeyDoor)
        {
            if (JudgeIsReachDoor(room->door[i]))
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
            if (JudgeIsReachDoor(room->door[i]))
            {
                return RoomOfTheDoor(room->door[i],room);
            }
        }else if (room -> door[i]->DetailType == StoreDoor)
        {
            if (JudgeIsReachDoor(room->door[i]))
            {
                return RoomOfTheDoor(room->door[i],room);
            }
        }else if (room -> door[i]->DetailType == CurseDoor)
        {
            if (JudgeIsReachDoor(room->door[i]))
            {
                if (!player->IsInvincible)
                {
                    PlayerHurt(1);
                    if (player->PlayerTrinket && player->PlayerTrinket->DetailType == SwallowCoin)
                    {
                        SwallowCoinEffect();
                    }
                }
                return RoomOfTheDoor(room->door[i],room);
            }
        }else if (room -> door[i]->DetailType == BossDoor)
        {
            if (JudgeIsReachDoor(room->door[i]))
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
            if (JudgeIsReachDoor(room->door[i]))
            {
                return RoomOfTheDoor(room->door[i],room);
            }
        }else if (room -> door[i]->DetailType == Portal && room->door[i]->IsOpen)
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
                    NextMap = map4;
                }
                return NULL;
            }
        }
    }
    return NULL;
}

bool JudgeIsReachDoor(Square* door)
{
    if ((player->x+player->w/2)/SQUARE_SIZE == door->x && (player->y+player->h/2)/SQUARE_SIZE == door->y)
    {
        return true;
    }
    return false;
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
    if (b->x < player->x + player->w/2 && b->x + b->w > player->x + player->w/2 && b->y < player->y + player->h/2 && b->y + b->h > player->y + player->h/2)
    {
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
        if (((player->x+player->w/2 < monster->x + monster->w && player->x + player->w/2 > monster->x) || (player->y+player->h/2 < monster->y + monster->h && player->y + player->h/2 > monster->y))
            && Distance(player->x+player->w/2,player->y+player->h/2,monster->x+monster->w/2,monster->y+monster->h/2) < monster->DetectRange) return true;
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
    if (target->x < SQUARE_SIZE || target->x + target->w > (room->RoomWidth-1)*SQUARE_SIZE || target->y < SQUARE_SIZE || target->y + target->h > (room->RoomHeight-1)*SQUARE_SIZE)return false;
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
    switch (player->facing)
    {
        case U:
            if (room->Squares[player->y/SQUARE_SIZE][(player->x+player->w/2)/SQUARE_SIZE].type == Door && room->Squares[player->y/SQUARE_SIZE][(player->x+player->w/2)/SQUARE_SIZE].IsReach)return true;
            break;
        case D:
            if (room->Squares[(player->y+player->h-1)/SQUARE_SIZE][(player->x+player->w/2)/SQUARE_SIZE].type == Door && room->Squares[(player->y+player->h-1)/SQUARE_SIZE][(player->x+player->w/2)/SQUARE_SIZE].IsReach)return true;
            break;
        case L:
            if (room->Squares[(player->y+player->h/2)/SQUARE_SIZE][player->x/SQUARE_SIZE].type == Door && room->Squares[(player->y+player->h/2)/SQUARE_SIZE][player->x/SQUARE_SIZE].IsReach)return true;
            break;
        case R:
            if (room->Squares[(player->y+player->h/2)/SQUARE_SIZE][(player->x+player->w)/SQUARE_SIZE].type == Door && room->Squares[(player->y+player->h/2)/SQUARE_SIZE][(player->x+player->w)/SQUARE_SIZE].IsReach)return true;
            break;
        default:
            break;
    }
    if (player->x < SQUARE_SIZE || player->x + player->w > (room->RoomWidth-1)*SQUARE_SIZE || player->y < SQUARE_SIZE || player->y + player->h > (room->RoomHeight-1)*SQUARE_SIZE)return false;
    if (player->CanFly)return true;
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
        }else if (room->door[i]->DetailType == HideDoor)
        {
            if (!room->IsExistMonster && room->door[i]->IsOpen)
            {
                room->door[i]->IsReach = true;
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
        if (TargetEntity->type == barrier && TargetEntity->DetailType == spike && ((player->PlayerTrinket != NULL && player->PlayerTrinket->DetailType == Callus) || player->CanFly) )return false;
        if (!player->IsInvincible)
        {
            PlayerHurt(TargetEntity->DamageValue);
            return true;
        }
    }
    return false;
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
        CreateProp(-1,room,room->RoomWidth/2,room->RoomHeight/2);
        if (room->type == BossRoom)
        {
            CreateProp(-2,room,room->RoomWidth/2,room->RoomHeight/2+1);
        }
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
    if (monster->SurfaceSwitchDelay>0)
    {
        monster->SurfaceSwitchDelay--;
        return;
    }
    if (monster->SurfaceSituation == 1)
    {
        monster->surface = monster->surface1;
        monster->SurfaceSituation = 2;
        monster->SurfaceSwitchDelay = 10;
    }else if (monster->SurfaceSituation == 2)
    {
        monster->surface = monster->surface2;
        monster->SurfaceSituation = 1;
        monster->SurfaceSwitchDelay = 10;
    }
}

void DetectSack(Entity* Monster)
{
    if (Monster->DelayTime > 0)Monster->DelayTime--;
    if (Monster->DelayTime == 0 && Monster->hp < Monster->hp_max)
    {
        Monster->hp++;
        IsLimitValue(&Monster->hp,Monster->hp_max);
        Monster->DelayTime = 60;
    }
    if (Monster->hp > 0 && Monster->hp <=2)
    {
        Monster->surface = IMG_Load("./external/image/Sack5.png");
    }else if (Monster->hp > 2 && Monster->hp <=4)
    {
        Monster->surface = IMG_Load("./external/image/Sack4.png");
    }else if (Monster->hp > 4 && Monster->hp <=6)
    {
        Monster->surface = IMG_Load("./external/image/Sack3.png");
    }else if (Monster->hp > 6 && Monster->hp <=8)
    {
        Monster->surface = IMG_Load("./external/image/Sack2.png");
    }else if (Monster->hp > 8 && Monster->hp <= Monster->hp_max)
    {
        Monster->surface = IMG_Load("./external/image/Sack1.png");
    }
    if (Monster->hp == Monster->hp_max && Monster->DelayTime == 0)
    {
        CreateSpider(room,Monster->x/SQUARE_SIZE,Monster->y/SQUARE_SIZE);
        Monster->DelayTime = 80;
    }
    Entity* temp = room->entities.head;
    while (temp != NULL)
    {
        Entity* Temp = temp;
        temp = temp->next;
        if (Temp->type == monster && Temp->DetailType == Sack && JudgeCrashEntity(Temp,Monster) && Temp != Monster)RemoveEntity(&room->entities,Temp);
    }
}

void DetectBoil(Entity* Monster)
{
    if (Monster->DelayTime > 0)Monster->DelayTime--;
    if (Monster->DelayTime == 0 && Monster->hp < Monster->hp_max)
    {
        Monster->hp++;
        IsLimitValue(&Monster->hp,Monster->hp_max);
        Monster->DelayTime = 60;
    }
    if (Monster->hp > 0 && Monster->hp <=2)
    {
        Monster->surface = IMG_Load("./external/image/Boil5.png");
    }else if (Monster->hp > 2 && Monster->hp <=4)
    {
        Monster->surface = IMG_Load("./external/image/Boil4.png");
    }else if (Monster->hp > 4 && Monster->hp <=6)
    {
        Monster->surface = IMG_Load("./external/image/Boil3.png");
    }else if (Monster->hp > 6 && Monster->hp <=8)
    {
        Monster->surface = IMG_Load("./external/image/Boil2.png");
    }else if (Monster->hp > 8 && Monster->hp <= Monster->hp_max)
    {
        Monster->surface = IMG_Load("./external/image/Boil1.png");
    }
    if (Monster->hp == Monster->hp_max && Monster->DelayTime == 0)
    {
        CreateBuffetMonster1(Monster,1,0);
        CreateBuffetMonster1(Monster,-1,0);
        CreateBuffetMonster1(Monster,0,1);
        CreateBuffetMonster1(Monster,0,-1);
        CreateBuffetMonster1(Monster,1,1);
        CreateBuffetMonster1(Monster,-1,1);
        CreateBuffetMonster1(Monster,1,-1);
        CreateBuffetMonster1(Monster,-1,-1);
        Monster->DelayTime = 80;
    }
    Entity* temp = room->entities.head;
    while (temp != NULL)
    {
        Entity* Temp = temp;
        temp = temp->next;
        if (Temp->type == monster && Temp->DetailType == Boil && JudgeCrashEntity(Temp,Monster) && Temp != Monster)RemoveEntity(&room->entities,Temp);
    }
}

void DetectMaw(Entity* Monster)
{
    if (Monster->DelayTime > 0)
    {
        Monster->DelayTime--;
        return;
    }
    if (JudgeMonsterRange(Monster))
    {
        double dx = player->x - Monster->x;
        double dy = player->y - Monster->y;
        double length = sqrt(dx*dx + dy*dy);
        if (length > 0)
        {
            CreateBuffetMonster1(Monster,dx/length,dy/length);
        }
        Monster->DelayTime = 80;
    }
}

void DetectHost(Entity* Monster)
{
    if (Monster->DelayTime > 0)
    {
        Monster->DelayTime--;
        return;
    }
    if (Monster->SurfaceSituation == -1)
    {
        Monster->IsInvincible = true;
        Monster->surface = Monster->surface1;
        Monster->SurfaceSituation = 0;
    }
    if (JudgeMonsterRange(Monster) && Monster->SurfaceSituation == 0)
    {
        Monster->IsInvincible = false;
        Monster->surface = Monster->surface2;
        Monster->SurfaceSituation = -1;
        double dx = player->x - Monster->x;
        double dy = player->y - Monster->y;
        double length = sqrt(dx*dx + dy*dy);
        if (length > 0)
        {
            CreateBuffetMonster1(Monster,dx/length,dy/length);
        }
        Monster->DelayTime = 80;
    }
}