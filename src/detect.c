//
// Created by 24125 on 25-1-19.
//
#include <math.h>

#include "common.h"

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

static void DetectBossEntity(void)
{
    DetectBoss();
    if (Boss != NULL && Boss->hp <= 0)
    {
        RemoveEntity(&room->entities, Boss);
        Boss = NULL;
        AudioPlaySfx(SFX_BOSS_DEFEAT);
    }
}

static void DetectCurrentEntity(Entity* target)
{
    switch (target->type)
    {
    case buffet:
        DetectBuffet(target);
        break;
    case barrier:
        DetectBarrier(target);
        break;
    case monster:
        DetectMonster(target);
        break;
    case BombEntity:
        DetectBomb(target);
        break;
    case boss:
        DetectBossEntity();
        break;
    default:
        break;
    }
}

void DetectEntity()
{
    Entity* Target = room->entities.head;
    while (Target != NULL)
    {
        Entity* current = Target;
        Target = Target->next;
        DetectCurrentEntity(current);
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
                    if (buffet->attr == friendly)
                    {
                        AudioPlaySfx(SFX_HIT);
                    }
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

static void UpdateMonsterCooldown(Entity* monster)
{
    if (monster->CanShoot && monster->ShootDelay > 0)
    {
        monster->ShootDelay--;
    }
    if (monster->IsMoveable && monster->MoveDelay > 0)
    {
        monster->MoveDelay--;
    }
}

static void DetectMonsterDetailBehavior(Entity* monster)
{
    if (monster->DetailType == Sack)
    {
        DetectSack(monster);
    }
    else if (monster->DetailType == Boil)
    {
        DetectBoil(monster);
    }
    else if (monster->DetailType == Maw)
    {
        DetectMaw(monster);
    }
    else if (monster->DetailType == Host)
    {
        DetectHost(monster);
    }
}

static void DetectMonsterBarrierDamage(Entity* monster)
{
    Entity* entity = room->entities.head;

    while (entity != NULL)
    {
        if (entity->type == barrier && entity->CanHurt)
        {
            if (JudgeCrashEntity(entity, monster) && entity->attr != monster->attr && !entity->IsInvincible)
            {
                if (entity->DetailType == RedFire || entity->DetailType == BlueFire)
                {
                    monster->hp -= 6;
                }
                else if (entity->DetailType == spike)
                {
                    monster->hp -= 2;
                }
            }
        }
        entity = entity->next;
    }
}

static void HandleMonsterDeath(Entity* monster)
{
    if (monster->DetailType == Mulligan)
    {
        CreateMonster(RedFly, room, monster->x / SQUARE_SIZE, monster->y / SQUARE_SIZE);
        CreateMonster(RedFly, room, monster->x / SQUARE_SIZE + 0.5, monster->y / SQUARE_SIZE);
        CreateMonster(RedFly, room, monster->x / SQUARE_SIZE, monster->y / SQUARE_SIZE + 0.5);
        CreateMonster(RedFly, room, monster->x / SQUARE_SIZE + 0.5, monster->y / SQUARE_SIZE + 0.5);
    }
    else if (monster->DetailType == Squirt)
    {
        CreateDip(room, monster->x / SQUARE_SIZE, monster->y / SQUARE_SIZE);
        CreateDip(room, monster->x / SQUARE_SIZE + 0.5, monster->y / SQUARE_SIZE);
    }

    RemoveEntity(&room->entities, monster);
}

void DetectMonster(Entity* monster)
{
    UpdateMonsterCooldown(monster);
    UpdateMonsterSurface(monster);
    DetectMonsterDetailBehavior(monster);
    DetectMonsterBarrierDamage(monster);
    if (monster->hp <= 0)
    {
        HandleMonsterDeath(monster);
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

static void OpenKeyDoor(Square* door)
{
    door->IsOpen = true;
    door->IsReach = true;
    door->surface = AssetLoadSurface("./external/image/CommonDoorOpen.png");
}

static void OpenLinkedKeyDoor(Room* target_room)
{
    for (int i = 0; i < target_room->DoorNumber; i++)
    {
        if (target_room->door[i]->DetailType == KeyDoor && RoomOfTheDoor(target_room->door[i], target_room) == room)
        {
            OpenKeyDoor(target_room->door[i]);
            break;
        }
    }
}

static Room* HandleKeyDoor(Square* door)
{
    Room* target_room = RoomOfTheDoor(door, room);

    if (!door->IsOpen)
    {
        player->KeyNumber--;
        OpenKeyDoor(door);
        OpenLinkedKeyDoor(target_room);
    }

    return target_room;
}

static Room* HandleCurseDoor(Square* door)
{
    if (!player->IsInvincible)
    {
        PlayerHurt(1);
        if (player->PlayerTrinket && player->PlayerTrinket->DetailType == SwallowCoin)
        {
            SwallowCoinEffect();
        }
    }

    return RoomOfTheDoor(door, room);
}

static Room* HandleBossDoor(Square* door)
{
    Room* target_room = RoomOfTheDoor(door, room);
    Boss = NULL;
    if (target_room != NULL)
    {
        Entity* e = target_room->entities.head;
        while (e != NULL)
        {
            if (e->type == boss)
            {
                Boss = e;
                break;
            }
            e = e->next;
        }
    }

    return target_room;
}

static bool IsPlayerInsidePortal(Square* door)
{
    int cx = player->x + player->w / 2;
    int cy = player->y + player->h / 2;

    return cx > door->x * SQUARE_SIZE + SQUARE_SIZE / 5
        && cx < door->x * SQUARE_SIZE + SQUARE_SIZE / 5 * 4
        && cy > door->y * SQUARE_SIZE + SQUARE_SIZE / 5
        && cy < door->y * SQUARE_SIZE + SQUARE_SIZE / 5 * 4;
}

static void UpdateNextMapFromPortal(void)
{
    IsUpdateMap = true;
    if (map == map1)
    {
        NextMap = map2;
    }
    else if (map == map2)
    {
        NextMap = map3;
    }
    else if (map == map3)
    {
        NextMap = map4;
    }
}

static Room* HandleDoorReach(Square* door)
{
    switch (door->DetailType)
    {
    case CommonDoor:
    case GoldenDoor:
    case StoreDoor:
    case HideDoor:
        return RoomOfTheDoor(door, room);
    case KeyDoor:
        return HandleKeyDoor(door);
    case CurseDoor:
        return HandleCurseDoor(door);
    case BossDoor:
        return HandleBossDoor(door);
    case Portal:
        if (door->IsOpen && IsPlayerInsidePortal(door))
        {
            UpdateNextMapFromPortal();
        }
        return NULL;
    default:
        return NULL;
    }
}

Room* PlayerReachDoor()
{
    for (int i = 0;i < room->DoorNumber;i++)
    {
        if (room->door[i]->DetailType == Portal)
        {
            if (HandleDoorReach(room->door[i]) == NULL)
            {
                continue;
            }
        }
        else if (JudgeIsReachDoor(room->door[i]))
        {
            return HandleDoorReach(room->door[i]);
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
    return false;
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

static bool IsReachableDoorCell(int gx, int gy)
{
    if (gx < 0 || gx >= room->RoomWidth || gy < 0 || gy >= room->RoomHeight)
    {
        return false;
    }
    return room->Squares[gy][gx].type == Door && room->Squares[gy][gx].IsReach;
}

bool JudgeLocationValidPlayer()
{
    const int pad = 8;
    int left = player->x + pad;
    int right = player->x + player->w - 1 - pad;
    int top = player->y + pad;
    int bottom = player->y + player->h - 1 - pad;
    int cx = player->x + player->w / 2;
    int cy = player->y + player->h / 2;

    if (left < 0 || right >= room->RoomWidth * SQUARE_SIZE || top < 0 || bottom >= room->RoomHeight * SQUARE_SIZE)
    {
        return false;
    }

    bool outside_inner = (left < SQUARE_SIZE || right >= (room->RoomWidth - 1) * SQUARE_SIZE ||
                          top < SQUARE_SIZE || bottom >= (room->RoomHeight - 1) * SQUARE_SIZE);
    if (outside_inner)
    {
        if (top < SQUARE_SIZE && IsReachableDoorCell(cx / SQUARE_SIZE, 0))
        {
            return true;
        }
        if (bottom >= (room->RoomHeight - 1) * SQUARE_SIZE && IsReachableDoorCell(cx / SQUARE_SIZE, room->RoomHeight - 1))
        {
            return true;
        }
        if (left < SQUARE_SIZE && IsReachableDoorCell(0, cy / SQUARE_SIZE))
        {
            return true;
        }
        if (right >= (room->RoomWidth - 1) * SQUARE_SIZE && IsReachableDoorCell(room->RoomWidth - 1, cy / SQUARE_SIZE))
        {
            return true;
        }
        return false;
    }

    if (player->CanFly)
    {
        return true;
    }
    if (!room->Squares[top / SQUARE_SIZE][left / SQUARE_SIZE].IsReach) return false;
    if (!room->Squares[bottom / SQUARE_SIZE][left / SQUARE_SIZE].IsReach) return false;
    if (!room->Squares[top / SQUARE_SIZE][right / SQUARE_SIZE].IsReach) return false;
    if (!room->Squares[bottom / SQUARE_SIZE][right / SQUARE_SIZE].IsReach) return false;
    return true;
}

static bool CanUpdateClosedDoor(const Square* door)
{
    return !room->IsExistMonster && !door->IsOpen;
}

static void OpenDoor(Square* door, const char* surface_path)
{
    door->surface = AssetLoadSurface(surface_path);
    door->IsReach = true;
    door->IsOpen = true;
}

static void UpdateDoorState(Square* door)
{
    switch (door->DetailType)
    {
    case CommonDoor:
        if (CanUpdateClosedDoor(door))
        {
            OpenDoor(door, "./external/image/CommonDoorOpen.png");
        }
        break;
    case KeyDoor:
        if (CanUpdateClosedDoor(door) && player->KeyNumber)
        {
            door->IsReach = true;
        }
        break;
    case GoldenDoor:
        if (CanUpdateClosedDoor(door))
        {
            OpenDoor(door, "./external/image/GoldenDoorOpen.png");
        }
        break;
    case StoreDoor:
        if (CanUpdateClosedDoor(door))
        {
            OpenDoor(door, "./external/image/StoreDoorOpen.png");
        }
        break;
    case CurseDoor:
        if (CanUpdateClosedDoor(door))
        {
            OpenDoor(door, "./external/image/CurseDoorOpen.png");
        }
        break;
    case BossDoor:
        if (CanUpdateClosedDoor(door))
        {
            OpenDoor(door, "./external/image/BossDoorOpen.png");
        }
        break;
    case HideDoor:
        if (!room->IsExistMonster && door->IsOpen)
        {
            door->IsReach = true;
        }
        break;
    case Portal:
        if (CanUpdateClosedDoor(door))
        {
            door->surface = AssetLoadSurface("./external/image/Portal.png");
            door->IsOpen = true;
        }
        break;
    default:
        break;
    }
}

void DetectDoorSituation()
{
    for (int i = 0; i < room->DoorNumber; i++)
    {
        UpdateDoorState(room->door[i]);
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

static bool IsSafeDropTile(Room* target_room, int gx, int gy)
{
    if (target_room == NULL || gx <= 0 || gx >= target_room->RoomWidth - 1 || gy <= 0 || gy >= target_room->RoomHeight - 1)
    {
        return false;
    }
    Square* sq = &target_room->Squares[gy][gx];
    if (sq->type != Floor || !sq->IsReach)
    {
        return false;
    }

    int cell_left = gx * SQUARE_SIZE;
    int cell_right = cell_left + SQUARE_SIZE;
    int cell_top = gy * SQUARE_SIZE;
    int cell_bottom = cell_top + SQUARE_SIZE;

    Entity* e = target_room->entities.head;
    while (e != NULL)
    {
        if (e->type == barrier || e->type == prop)
        {
            if (e->x < cell_right && e->x + e->w > cell_left &&
                e->y < cell_bottom && e->y + e->h > cell_top)
            {
                return false;
            }
        }
        e = e->next;
    }
    return true;
}

static bool FindSafeDropTile(Room* target_room, int pref_x, int pref_y, int* out_x, int* out_y)
{
    if (IsSafeDropTile(target_room, pref_x, pref_y))
    {
        *out_x = pref_x;
        *out_y = pref_y;
        return true;
    }

    int max_radius = MAX(target_room->RoomWidth, target_room->RoomHeight);
    for (int radius = 1; radius < max_radius; radius++)
    {
        for (int dy = -radius; dy <= radius; dy++)
        {
            for (int dx = -radius; dx <= radius; dx++)
            {
                if (ABS(dx) != radius && ABS(dy) != radius)
                {
                    continue;
                }
                int nx = pref_x + dx;
                int ny = pref_y + dy;
                if (IsSafeDropTile(target_room, nx, ny))
                {
                    *out_x = nx;
                    *out_y = ny;
                    return true;
                }
            }
        }
    }
    return false;
}

void DetectBonus()
{
    if (room->bonus && !room->IsExistMonster)
    {
        int drop_x = room->RoomWidth / 2;
        int drop_y = room->RoomHeight / 2;
        if (FindSafeDropTile(room, drop_x, drop_y, &drop_x, &drop_y))
        {
            CreateProp(-1, room, drop_x, drop_y);
        }
        if (room->type == BossRoom)
        {
            int boss_x = room->RoomWidth / 2;
            int boss_y = room->RoomHeight / 2 + 1;
            if (FindSafeDropTile(room, boss_x, boss_y, &boss_x, &boss_y))
            {
                CreateProp(-2, room, boss_x, boss_y);
            }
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
        Monster->surface = AssetLoadSurface("./external/image/Sack5.png");
    }else if (Monster->hp > 2 && Monster->hp <=4)
    {
        Monster->surface = AssetLoadSurface("./external/image/Sack4.png");
    }else if (Monster->hp > 4 && Monster->hp <=6)
    {
        Monster->surface = AssetLoadSurface("./external/image/Sack3.png");
    }else if (Monster->hp > 6 && Monster->hp <=8)
    {
        Monster->surface = AssetLoadSurface("./external/image/Sack2.png");
    }else if (Monster->hp > 8 && Monster->hp <= Monster->hp_max)
    {
        Monster->surface = AssetLoadSurface("./external/image/Sack1.png");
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
        Monster->surface = AssetLoadSurface("./external/image/Boil5.png");
    }else if (Monster->hp > 2 && Monster->hp <=4)
    {
        Monster->surface = AssetLoadSurface("./external/image/Boil4.png");
    }else if (Monster->hp > 4 && Monster->hp <=6)
    {
        Monster->surface = AssetLoadSurface("./external/image/Boil3.png");
    }else if (Monster->hp > 6 && Monster->hp <=8)
    {
        Monster->surface = AssetLoadSurface("./external/image/Boil2.png");
    }else if (Monster->hp > 8 && Monster->hp <= Monster->hp_max)
    {
        Monster->surface = AssetLoadSurface("./external/image/Boil1.png");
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