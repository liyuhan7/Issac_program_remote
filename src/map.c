
#include <math.h>

#include "common.h"

typedef struct
{
    MonsterType type;
    double x;
    double y;
} MonsterSpawn;

typedef struct
{
    BarrierType type;
    int x;
    int y;
} BarrierSpawn;

typedef struct
{
    PropType type;
    int x;
    int y;
} PropSpawn;

void LoadSquares()
{
    for (int i = 0 ; i < room->RoomHeight ; i++)
    {
        for (int j = 0 ; j < room->RoomWidth ; j++)
        {
            DrawSquare(&(room->Squares[i][j]));
        }
    }
}

void LoadEntities()
{
    Entity* entity = room->entities.head;
    while(entity != NULL)
    {
        if (entity->type == barrier)
        {
            DrawEntity(entity);
        }
        entity = entity->next;
    }
    entity = room->entities.head;
    while(entity != NULL)
    {
        if (entity->type != barrier)
        {
            DrawEntity(entity);
        }
        entity = entity->next;
    }
}

void LoadPlayer()
{
    DrawPlayerIcon();
    DrawPlayer();
    DrawPlayerProps();
    DrawPickUpPropEffect();
}

Room* CreateInitialRoom(int type,Map* MAP)
{
    Room *ROOM = (Room*)calloc(1,sizeof(Room));
    ROOM->type = InitialRoom;
    ROOM->IsVisible = true;
    ROOM->RoomWidth = COMMON_ROOM_WIDTH;
    ROOM->RoomHeight = COMMON_ROOM_HEIGHT;
    ROOM->D = NULL;
    ROOM->U = NULL;
    ROOM->L = NULL;
    ROOM->R = NULL;
    ROOM->Squares = calloc(ROOM->RoomHeight, sizeof(*ROOM->Squares));
    if (type == 1)
    {
        CreateSquares(ROOM,InitialRoom1Squares);
        CreateEntities(ROOM,InitialRoom1Entities);
    }else if (type == 2)
    {
        CreateSquares(ROOM,InitialRoom2Squares);
        CreateEntities(ROOM,InitialRoom2Entities);
    }else if (type == 3)
    {
        CreateSquares(ROOM,InitialRoom3Squares);
        CreateEntities(ROOM,InitialRoom3Entities);
    }
    ROOM->IsExistMonster = false;
    AppendRoom(MAP,ROOM);
    return ROOM;
}

void DoEntity()
{
    Entity* target = room->entities.head;
    while (target != NULL)
    {
        if (target->type == boss)
        {
            DoBoss();
        }
        MoveEntity(target);
        target = target->next;
    }
}

void FreeRoom(Room *ROOM)
{
    if (ROOM == NULL)return;
    FreeEntity(&(ROOM->entities));
    for (int i = 0 ; i < ROOM->RoomHeight ; i++)
    {
        free(ROOM->Squares[i]);
    }
    free(ROOM->Squares);
    free(ROOM);
}

static int GetCommonWallDetailByFloor(int floor_index)
{
    switch (floor_index)
    {
    case 1:
        return CommonWall;
    case 2:
        return CommonWall1;
    default:
        return CommonWall2;
    }
}

static int GetCommonFloorDetailByFloor(int floor_index)
{
    switch (floor_index)
    {
    case 1:
        return CommonFloor;
    case 2:
        return CommonFloor1;
    default:
        return CommonFloor2;
    }
}

static int GetRoomWallDetail(RoomType room_type, int floor_index)
{
    switch (room_type)
    {
    case BonusRoom:
        return BonusRoomWall;
    case CurseRoom:
        return CurseRoomWall;
    case StoreRoom:
        return StoreRoomWall;
    case HideRoom:
        return HideRoomWall;
    default:
        return GetCommonWallDetailByFloor(floor_index);
    }
}

static int GetRoomFloorDetail(RoomType room_type, int floor_index)
{
    switch (room_type)
    {
    case CurseRoom:
        return CurseRoomFloor;
    case StoreRoom:
        return StoreRoomFloor;
    case HideRoom:
        return HideRoomFloor;
    case BossRoom:
        return BossRoomFloor;
    default:
        return GetCommonFloorDetailByFloor(floor_index);
    }
}

static SDL_Surface* LoadHideDoorSurface(Room* room_target, int floor_index)
{
    switch (room_target->type)
    {
    case HideRoom:
        return AssetLoadSurface("./external/image/HideRoomWall.png");
    case BonusRoom:
        return AssetLoadSurface("./external/image/BonusRoomWall.png");
    case CurseRoom:
        return AssetLoadSurface("./external/image/CurseRoomWall.png");
    case StoreRoom:
        return AssetLoadSurface("./external/image/StoreRoomWall.png");
    default:
        switch (GetCommonWallDetailByFloor(floor_index))
        {
        case CommonWall:
            return AssetLoadSurface("./external/image/wall1.png");
        case CommonWall1:
            return AssetLoadSurface("./external/image/wall2.png");
        default:
            return AssetLoadSurface("./external/image/wall3.png");
        }
    }
}

static SDL_Surface* LoadDoorSurface(Room* room_target, DoorType door_type, int floor_index)
{
    switch (door_type)
    {
    case CommonDoor:
        return AssetLoadSurface("./external/image/CommonDoorClose.png");
    case KeyDoor:
        return AssetLoadSurface("./external/image/KeyDoorClose.png");
    case GoldenDoor:
        return AssetLoadSurface("./external/image/GoldenDoorClose.png");
    case CurseDoor:
        return AssetLoadSurface("./external/image/CurseDoorClose.png");
    case StoreDoor:
        return AssetLoadSurface("./external/image/StoreDoorClose.png");
    case BossDoor:
        return AssetLoadSurface("./external/image/BossDoorClose.png");
    case HideDoor:
        return LoadHideDoorSurface(room_target, floor_index);
    default:
        return AssetLoadSurface("./external/image/BossRoomFloor.png");
    }
}

static Room* CreateProceduralRoom(Map* target_map, RoomType room_type, int floor_index, bool visible, bool bonus_reward)
{
    Room* room_target = calloc(1, sizeof(Room));
    SquareType layout[COMMON_ROOM_HEIGHT][COMMON_ROOM_WIDTH][2];
    EntityType entities[COMMON_ROOM_HEIGHT][COMMON_ROOM_WIDTH][2];
    int wall_detail = GetRoomWallDetail(room_type, floor_index);
    int floor_detail = GetRoomFloorDetail(room_type, floor_index);

    room_target->type = room_type;
    room_target->IsVisible = visible;
    room_target->RoomWidth = COMMON_ROOM_WIDTH;
    room_target->RoomHeight = COMMON_ROOM_HEIGHT;
    room_target->Squares = calloc(room_target->RoomHeight, sizeof(*room_target->Squares));
    room_target->bonus = bonus_reward;

    for (int i = 0; i < COMMON_ROOM_HEIGHT; i++)
    {
        for (int j = 0; j < COMMON_ROOM_WIDTH; j++)
        {
            entities[i][j][0] = -1;
            entities[i][j][1] = -1;
            if (i == 0 || i == COMMON_ROOM_HEIGHT - 1 || j == 0 || j == COMMON_ROOM_WIDTH - 1)
            {
                layout[i][j][0] = wall;
                layout[i][j][1] = wall_detail;
            }
            else
            {
                layout[i][j][0] = Floor;
                layout[i][j][1] = floor_detail;
            }
        }
    }

    CreateSquares(room_target, layout);
    CreateEntities(room_target, entities);
    AppendRoom(target_map, room_target);
    return room_target;
}

static void SetDoorSquare(Room* room_target, int x, int y, DoorType door_type, int floor_index)
{
    Square* square = &room_target->Squares[y][x];

    square->type = Door;
    square->DetailType = door_type;
    square->surface = LoadDoorSurface(room_target, door_type, floor_index);
    square->IsOpen = false;
    square->IsReach = (door_type == Portal);
    room_target->door[room_target->DoorNumber++] = square;
}

static void ConnectRooms(Room* source, Room* target, Vector direction, DoorType door_type, int floor_index)
{
    switch (direction)
    {
    case U:
        source->U = target;
        target->D = source;
        SetDoorSquare(source, COMMON_ROOM_WIDTH / 2, 0, door_type, floor_index);
        SetDoorSquare(target, COMMON_ROOM_WIDTH / 2, COMMON_ROOM_HEIGHT - 1, door_type, floor_index);
        break;
    case D:
        source->D = target;
        target->U = source;
        SetDoorSquare(source, COMMON_ROOM_WIDTH / 2, COMMON_ROOM_HEIGHT - 1, door_type, floor_index);
        SetDoorSquare(target, COMMON_ROOM_WIDTH / 2, 0, door_type, floor_index);
        break;
    case L:
        source->L = target;
        target->R = source;
        SetDoorSquare(source, 0, COMMON_ROOM_HEIGHT / 2, door_type, floor_index);
        SetDoorSquare(target, COMMON_ROOM_WIDTH - 1, COMMON_ROOM_HEIGHT / 2, door_type, floor_index);
        break;
    case R:
        source->R = target;
        target->L = source;
        SetDoorSquare(source, COMMON_ROOM_WIDTH - 1, COMMON_ROOM_HEIGHT / 2, door_type, floor_index);
        SetDoorSquare(target, 0, COMMON_ROOM_HEIGHT / 2, door_type, floor_index);
        break;
    default:
        break;
    }
}

static void AddMonsterSpawns(Room* room_target, const MonsterSpawn* spawns, int count)
{
    for (int i = 0; i < count; i++)
    {
        CreateMonster(spawns[i].type, room_target, spawns[i].x, spawns[i].y);
    }
    if (count > 0)
    {
        room_target->IsExistMonster = true;
    }
}

static void AddBarrierSpawns(Room* room_target, const BarrierSpawn* spawns, int count)
{
    for (int i = 0; i < count; i++)
    {
        CreateBarrier(spawns[i].type, room_target, spawns[i].x, spawns[i].y);
    }
}

static void AddPropSpawns(Room* room_target, const PropSpawn* spawns, int count)
{
    for (int i = 0; i < count; i++)
    {
        CreateProp(spawns[i].type, room_target, spawns[i].x, spawns[i].y);
    }
}

static Room* CreateScriptedInitialRoom(Map* target_map, int floor_index)
{
    return CreateProceduralRoom(target_map, InitialRoom, floor_index, true, false);
}

static Room* CreateScriptedBonusRoom(Map* target_map, int floor_index)
{
    Room* room_target = CreateProceduralRoom(target_map, BonusRoom, floor_index, true, false);
    const BarrierSpawn barriers[] = {
        {rock1, 5, 4},
        {rock2, 9, 4},
        {rock3, 7, 6},
    };

    AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
    CreateProp((PropType)-2, room_target, 7, 5);
    return room_target;
}

static Room* CreateScriptedStoreRoom(Map* target_map, int floor_index)
{
    Room* room_target = CreateProceduralRoom(target_map, StoreRoom, floor_index, true, false);
    const BarrierSpawn keepers[] = {{ShopKeeper, 7, 2}};

    AddBarrierSpawns(room_target, keepers, sizeof(keepers) / sizeof(*keepers));
    switch (floor_index)
    {
    case 1:
    {
        const PropSpawn props[] = {
            {key, 4, 6},
            {BombProp, 7, 6},
            {WholeHeart, 10, 6},
        };
        AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        break;
    }
    case 2:
    {
        const PropSpawn props[] = {
            {key, 4, 6},
            {BombProp, 7, 6},
            {CommonBox, 10, 6},
        };
        AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        break;
    }
    default:
    {
        const PropSpawn props[] = {
            {SoulHeart, 4, 6},
            {BombProp, 7, 6},
            {key, 10, 6},
        };
        AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        break;
    }
    }

    return room_target;
}

static Room* CreateScriptedCurseRoom(Map* target_map, int floor_index)
{
    Room* room_target = CreateProceduralRoom(target_map, CurseRoom, floor_index, true, false);

    switch (floor_index)
    {
    case 1:
    {
        const BarrierSpawn barriers[] = {
            {spike, 6, 5},
            {spike, 8, 5},
        };
        const PropSpawn props[] = {{RedBox, 7, 5}};
        AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
        AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        break;
    }
    case 2:
    {
        const BarrierSpawn barriers[] = {
            {CobWebs, 5, 4},
            {CobWebs, 9, 4},
            {spike, 7, 6},
        };
        const PropSpawn props[] = {
            {BlackHeart, 6, 5},
            {RedBox, 8, 5},
        };
        AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
        AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        break;
    }
    default:
    {
        const BarrierSpawn barriers[] = {
            {spike, 6, 4},
            {spike, 8, 4},
            {spike, 7, 6},
        };
        const PropSpawn props[] = {
            {GoldenBox, 7, 4},
            {BlackHeart, 7, 6},
        };
        AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
        AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        break;
    }
    }

    return room_target;
}

static Room* CreateScriptedHideRoom(Map* target_map, int floor_index, int pattern)
{
    Room* room_target = CreateProceduralRoom(target_map, HideRoom, floor_index, false, false);

    switch (floor_index)
    {
    case 1:
    {
        const PropSpawn props[] = {
            {coin, 6, 5},
            {BombProp, 7, 5},
            {key, 8, 5},
        };
        AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        break;
    }
    case 2:
    {
        const PropSpawn props[] = {
            {SoulHeart, 6, 5},
            {coin, 7, 5},
            {CommonBox, 8, 5},
        };
        AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        break;
    }
    default:
        if (pattern == 1)
        {
            const PropSpawn props[] = {
                {BlindRage, 6, 5},
                {coin, 7, 5},
                {GoldenBox, 8, 5},
            };
            AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        }
        else
        {
            const PropSpawn props[] = {
                {SwallowCoin, 6, 5},
                {BombProp, 7, 5},
                {SoulHeart, 8, 5},
            };
            AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        }
        break;
    }

    return room_target;
}

static Room* CreateScriptedLibraryRoom(Map* target_map, int floor_index, int pattern)
{
    Room* room_target = CreateProceduralRoom(target_map, Library, floor_index, true, false);

    switch (floor_index)
    {
    case 1:
    {
        const PropSpawn props[] = {
            {YumHeart, 6, 5},
            {BrotherBobby, 8, 5},
        };
        AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        break;
    }
    case 2:
    {
        const PropSpawn props[] = {
            {DeathBook, 6, 5},
            {GuppyPaw, 8, 5},
        };
        AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        break;
    }
    default:
        if (pattern == 1)
        {
            const PropSpawn props[] = {
                {DeathBook, 6, 5},
                {Cbook, 8, 5},
            };
            AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        }
        else
        {
            const PropSpawn props[] = {
                {YumHeart, 6, 5},
                {DeathBook, 8, 5},
            };
            AddPropSpawns(room_target, props, sizeof(props) / sizeof(*props));
        }
        break;
    }

    return room_target;
}

static Room* CreateScriptedBossRoom(Map* target_map, int floor_index)
{
    Room* room_target = CreateProceduralRoom(target_map, BossRoom, floor_index, true, true);

    switch (floor_index)
    {
    case 1:
    {
        const BarrierSpawn barriers[] = {
            {rock1, 4, 4},
            {rock1, 10, 4},
        };
        CreateBoss(FlyDuke, room_target);
        AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
        break;
    }
    case 2:
    {
        const BarrierSpawn barriers[] = {
            {rock2, 5, 4},
            {rock2, 9, 4},
            {RedFire, 7, 7},
        };
        CreateBoss(Monstro, room_target);
        AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
        break;
    }
    default:
    {
        const BarrierSpawn barriers[] = {
            {rock3, 4, 4},
            {rock3, 10, 4},
            {RedFire, 6, 6},
            {RedFire, 8, 6},
        };
        CreateBoss(Gurdy, room_target);
        AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
        break;
    }
    }

    SetDoorSquare(room_target, COMMON_ROOM_WIDTH / 2, 2, Portal, floor_index);
    room_target->IsExistMonster = true;
    return room_target;
}

static Room* CreateScriptedCommonRoom(Map* target_map, int floor_index, int pattern)
{
    Room* room_target = CreateProceduralRoom(target_map, CommonRoom, floor_index, true, true);

    switch (floor_index)
    {
    case 1:
        switch (pattern)
        {
        case 1:
        {
            const MonsterSpawn monsters[] = {{Gaper, 5, 4}, {Gaper, 9, 4}, {CommonFly, 7, 6}};
            const BarrierSpawn barriers[] = {{rock1, 7, 4}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 2:
        {
            const MonsterSpawn monsters[] = {{Pooter, 7, 3}, {Gaper, 5, 6}, {Gaper, 9, 6}};
            const BarrierSpawn barriers[] = {{rock2, 7, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 3:
        {
            const MonsterSpawn monsters[] = {{RedFly, 5, 4}, {RedFly, 9, 4}, {Spider, 7, 6}};
            const BarrierSpawn barriers[] = {{CobWebs, 6, 5}, {CobWebs, 8, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 4:
        {
            const MonsterSpawn monsters[] = {{FrowningGaper, 7, 3}, {CommonFly, 5, 6}, {CommonFly, 9, 6}, {Pooter, 7, 7}};
            const BarrierSpawn barriers[] = {{rock1, 5, 5}, {rock1, 9, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 5:
        {
            const MonsterSpawn monsters[] = {{ShootGaper, 7, 3}, {CommonFly, 5, 6}, {CommonFly, 9, 6}};
            const BarrierSpawn barriers[] = {{rock3, 7, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        default:
        {
            const MonsterSpawn monsters[] = {{Gaper, 5, 4}, {Gaper, 9, 4}, {Pooter, 7, 6}, {RedFly, 7, 3}};
            const BarrierSpawn barriers[] = {{RedFire, 6, 5}, {RedFire, 8, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        }
        break;
    case 2:
        switch (pattern)
        {
        case 1:
        {
            const MonsterSpawn monsters[] = {{Gaper, 5, 4}, {Pooter, 9, 4}, {CommonFly, 7, 6}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            break;
        }
        case 2:
        {
            const MonsterSpawn monsters[] = {{Clotty, 5, 4}, {Clotty, 9, 4}, {RedFly, 6, 6}, {RedFly, 8, 6}};
            const BarrierSpawn barriers[] = {{rock2, 7, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 3:
        {
            const MonsterSpawn monsters[] = {{Spider, 5, 4}, {Spider, 9, 4}, {Hopper, 7, 6}};
            const BarrierSpawn barriers[] = {{CobWebs, 7, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 4:
        {
            const MonsterSpawn monsters[] = {{Trite, 7, 3}, {Spider, 5, 6}, {Pooter, 9, 6}};
            const BarrierSpawn barriers[] = {{CobWebs, 6, 5}, {CobWebs, 8, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 5:
        {
            const MonsterSpawn monsters[] = {{ShootGaper, 7, 3}, {Clotty, 7, 6}, {CommonFly, 5, 5}, {CommonFly, 9, 5}};
            const BarrierSpawn barriers[] = {{rock1, 5, 6}, {rock1, 9, 6}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 6:
        {
            const MonsterSpawn monsters[] = {{Mulligan, 7, 4}, {Pooter, 5, 6}, {RedFly, 9, 6}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            break;
        }
        default:
        {
            const MonsterSpawn monsters[] = {{Maggot, 5, 4}, {Maggot, 9, 4}, {Hopper, 7, 6}};
            const BarrierSpawn barriers[] = {{rock3, 7, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        }
        break;
    default:
        switch (pattern)
        {
        case 1:
        {
            const MonsterSpawn monsters[] = {{Clotty, 5, 4}, {Pooter, 9, 4}, {Hopper, 7, 6}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            break;
        }
        case 2:
        {
            const MonsterSpawn monsters[] = {{ShootGaper, 7, 3}, {Hopper, 5, 6}, {Spider, 9, 6}, {RedFly, 7, 6}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            break;
        }
        case 3:
        {
            const MonsterSpawn monsters[] = {{Spider, 5, 4}, {Trite, 9, 4}, {Maggot, 7, 6}};
            const BarrierSpawn barriers[] = {{CobWebs, 7, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 4:
        {
            const MonsterSpawn monsters[] = {{Charger, 7, 3}, {Maggot, 5, 6}, {Maggot, 9, 6}};
            const BarrierSpawn barriers[] = {{rock2, 7, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 5:
        {
            const MonsterSpawn monsters[] = {{Host, 7, 4}, {Pooter, 5, 6}, {Pooter, 9, 6}};
            const BarrierSpawn barriers[] = {{RedFire, 6, 5}, {RedFire, 8, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 6:
        {
            const MonsterSpawn monsters[] = {{Sack, 7, 4}, {Spider, 5, 6}, {Spider, 9, 6}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            break;
        }
        case 7:
        {
            const MonsterSpawn monsters[] = {{Charger, 5, 4}, {Host, 9, 4}, {ShootGaper, 7, 6}};
            const BarrierSpawn barriers[] = {{rock3, 7, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        case 8:
        {
            const MonsterSpawn monsters[] = {{Boil, 7, 4}, {Dip, 5, 6}, {Dip, 9, 6}, {RedFly, 7, 7}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            break;
        }
        default:
        {
            const MonsterSpawn monsters[] = {{Host, 7, 3}, {Charger, 5, 6}, {Mulligan, 9, 6}};
            const BarrierSpawn barriers[] = {{rock1, 7, 5}, {CobWebs, 6, 5}, {CobWebs, 8, 5}};
            AddMonsterSpawns(room_target, monsters, sizeof(monsters) / sizeof(*monsters));
            AddBarrierSpawns(room_target, barriers, sizeof(barriers) / sizeof(*barriers));
            break;
        }
        }
        break;
    }

    return room_target;
}

static void CreateMap1Original(void)
{
    map1 = calloc(1,sizeof(Map));
    map = map1;
    Room *InitialRoom = CreateInitialRoom(1,map1);
    Room *CommonRoom1 = CreateCommonRoom(1,map1);
    Room *CommonRoom2 = CreateCommonRoom(2,map1);
    Room *CommonRoom3 = CreateCommonRoom(3,map1);
    Room *CommonRoom4 = CreateCommonRoom(4,map1);
    Room *CommonRoom5 = CreateCommonRoom(5,map1);
    Room *CommonRoom6 = CreateCommonRoom(6,map1);
    Room *BonusRoom1 = CreateBonusRoom(1,map1);
    Room *BonusRoom2 = CreateBonusRoom(2,map1);
    Room *StoreRoom = CreateStoreRoom(1,map1);
    Room *CurseRoom = CreateCurseRoom(1,map1);
    Room *BossRoom = CreateBossRoom(1,map1);
    Room *HideRoom = CreateHideRoom(1,map1);
    Room *Library = CreateLibrary(1,map1);
    InitialRoom->U = CommonRoom1;
    CommonRoom1->D = InitialRoom;
    InitialRoom->R = BonusRoom1;
    BonusRoom1->L = InitialRoom;
    InitialRoom->D = CommonRoom2;
    CommonRoom2->U = InitialRoom;
    InitialRoom->L = CurseRoom;
    CurseRoom->R = InitialRoom;
    CommonRoom1->L = BossRoom;
    BossRoom->R = CommonRoom1;
    CommonRoom1->U = CommonRoom3;
    CommonRoom3->D = CommonRoom1;
    CommonRoom3->L = HideRoom;
    HideRoom->R = CommonRoom3;
    CommonRoom3->R = StoreRoom;
    StoreRoom->L = CommonRoom3;
    CommonRoom3->U = CommonRoom5;
    CommonRoom5->D = CommonRoom3;
    HideRoom->U = CommonRoom4;
    CommonRoom4->D = HideRoom;
    CommonRoom4->R = CommonRoom5;
    CommonRoom5->L = CommonRoom4;
    CommonRoom5->U = Library;
    Library->D = CommonRoom5;
    CommonRoom5->R = CommonRoom6;
    CommonRoom6->L = CommonRoom5;
    CommonRoom6->R = BonusRoom2;
    BonusRoom2->L = CommonRoom6;
}

static void CreateMap1VariantA(void)
{
    map1 = calloc(1, sizeof(Map));
    map = map1;

    Room* start = CreateScriptedInitialRoom(map1, 1);
    Room* common1 = CreateScriptedCommonRoom(map1, 1, 1);
    Room* common2 = CreateScriptedCommonRoom(map1, 1, 2);
    Room* common3 = CreateScriptedCommonRoom(map1, 1, 3);
    Room* common4 = CreateScriptedCommonRoom(map1, 1, 4);
    Room* common5 = CreateScriptedCommonRoom(map1, 1, 5);
    Room* bonus1 = CreateScriptedBonusRoom(map1, 1);
    Room* bonus2 = CreateScriptedBonusRoom(map1, 1);
    Room* store = CreateScriptedStoreRoom(map1, 1);
    Room* curse = CreateScriptedCurseRoom(map1, 1);
    Room* hide = CreateScriptedHideRoom(map1, 1, 1);
    Room* library = CreateScriptedLibraryRoom(map1, 1, 1);
    Room* boss = CreateScriptedBossRoom(map1, 1);

    ConnectRooms(start, common1, U, CommonDoor, 1);
    ConnectRooms(start, common2, R, CommonDoor, 1);
    ConnectRooms(start, common3, D, CommonDoor, 1);
    ConnectRooms(start, curse, L, CurseDoor, 1);
    ConnectRooms(common1, common4, U, CommonDoor, 1);
    ConnectRooms(common1, common5, R, CommonDoor, 1);
    ConnectRooms(common2, boss, R, BossDoor, 1);
    ConnectRooms(common3, bonus1, L, CommonDoor, 1);
    ConnectRooms(common3, store, R, StoreDoor, 1);
    ConnectRooms(common4, hide, L, HideDoor, 1);
    ConnectRooms(common4, bonus2, R, CommonDoor, 1);
    ConnectRooms(common4, library, U, CommonDoor, 1);
}

static void CreateMap1VariantB(void)
{
    map1 = calloc(1, sizeof(Map));
    map = map1;

    Room* start = CreateScriptedInitialRoom(map1, 1);
    Room* common1 = CreateScriptedCommonRoom(map1, 1, 1);
    Room* common2 = CreateScriptedCommonRoom(map1, 1, 2);
    Room* common3 = CreateScriptedCommonRoom(map1, 1, 6);
    Room* common4 = CreateScriptedCommonRoom(map1, 1, 3);
    Room* common5 = CreateScriptedCommonRoom(map1, 1, 4);
    Room* bonus1 = CreateScriptedBonusRoom(map1, 1);
    Room* bonus2 = CreateScriptedBonusRoom(map1, 1);
    Room* store = CreateScriptedStoreRoom(map1, 1);
    Room* curse = CreateScriptedCurseRoom(map1, 1);
    Room* hide = CreateScriptedHideRoom(map1, 1, 1);
    Room* library = CreateScriptedLibraryRoom(map1, 1, 1);
    Room* boss = CreateScriptedBossRoom(map1, 1);

    ConnectRooms(start, common1, U, CommonDoor, 1);
    ConnectRooms(start, common4, D, CommonDoor, 1);
    ConnectRooms(start, common5, L, CommonDoor, 1);
    ConnectRooms(start, bonus1, R, CommonDoor, 1);
    ConnectRooms(common5, curse, L, CurseDoor, 1);
    ConnectRooms(common4, store, R, StoreDoor, 1);
    ConnectRooms(common1, hide, U, HideDoor, 1);
    ConnectRooms(common1, common2, R, CommonDoor, 1);
    ConnectRooms(common2, library, U, CommonDoor, 1);
    ConnectRooms(common2, common3, R, CommonDoor, 1);
    ConnectRooms(common3, bonus2, U, CommonDoor, 1);
    ConnectRooms(common3, boss, R, BossDoor, 1);
}

#define PROC_GRID_SIZE 9

typedef struct
{
    bool used;
    RoomType type;
    int dist;
    Room* room;
} ProcCell;

static unsigned int ProcNextRand(unsigned int* state)
{
    unsigned int x = *state;
    if (x == 0)
    {
        x = 0x6D2B79F5u;
    }
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static int ProcCountNeighbors(const ProcCell grid[PROC_GRID_SIZE][PROC_GRID_SIZE], int x, int y)
{
    static const int dx[4] = {0, 0, -1, 1};
    static const int dy[4] = {-1, 1, 0, 0};
    int count = 0;

    for (int d = 0; d < 4; d++)
    {
        int nx = x + dx[d];
        int ny = y + dy[d];
        if (nx >= 0 && nx < PROC_GRID_SIZE && ny >= 0 && ny < PROC_GRID_SIZE && grid[ny][nx].used)
        {
            count++;
        }
    }
    return count;
}

static DoorType ProcDoorBetween(RoomType a, RoomType b)
{
    if (a == HideRoom || b == HideRoom) return HideDoor;
    if (a == BossRoom || b == BossRoom) return BossDoor;
    if (a == CurseRoom || b == CurseRoom) return CurseDoor;
    if (a == StoreRoom || b == StoreRoom) return StoreDoor;
    if (a == BonusRoom || b == BonusRoom) return GoldenDoor;
    return CommonDoor;
}

static bool ProcPlaceSpecialFallback(ProcCell grid[PROC_GRID_SIZE][PROC_GRID_SIZE], RoomType special_type, unsigned int* rng)
{
    static const int dx[4] = {0, 0, -1, 1};
    static const int dy[4] = {-1, 1, 0, 0};
    int cand_x[64];
    int cand_y[64];
    int cand_count = 0;

    for (int y = 0; y < PROC_GRID_SIZE; y++)
    {
        for (int x = 0; x < PROC_GRID_SIZE; x++)
        {
            if (grid[y][x].used)
            {
                continue;
            }
            int adj = 0;
            bool adj_boss = false;
            for (int d = 0; d < 4; d++)
            {
                int nx = x + dx[d];
                int ny = y + dy[d];
                if (nx >= 0 && nx < PROC_GRID_SIZE && ny >= 0 && ny < PROC_GRID_SIZE && grid[ny][nx].used)
                {
                    adj++;
                    if (grid[ny][nx].type == BossRoom || grid[ny][nx].type == HideRoom)
                    {
                        adj_boss = true;
                    }
                }
            }
            if (adj == 1 && !adj_boss && cand_count < 64)
            {
                cand_x[cand_count] = x;
                cand_y[cand_count] = y;
                cand_count++;
            }
        }
    }

    if (cand_count == 0)
    {
        return false;
    }
    int pick = (int)(ProcNextRand(rng) % (unsigned int)cand_count);
    grid[cand_y[pick]][cand_x[pick]].used = true;
    grid[cand_y[pick]][cand_x[pick]].type = special_type;
    grid[cand_y[pick]][cand_x[pick]].dist = 2;
    return true;
}

static Map* CreateProceduralFloor(int floor_index)
{
    static const int dx[4] = {0, 0, -1, 1};
    static const int dy[4] = {-1, 1, 0, 0};
    static const Vector dirs[4] = {U, D, L, R};

    unsigned int rng = (RunSeed != 0 ? RunSeed : (unsigned int)time(NULL)) ^ (unsigned int)(floor_index * 0x9E3779B9u);
    int target_rooms = (floor_index == 1) ? 10 : ((floor_index == 2) ? 12 : 14);

    ProcCell grid[PROC_GRID_SIZE][PROC_GRID_SIZE];
    memset(grid, 0, sizeof(grid));

    int sx = PROC_GRID_SIZE / 2;
    int sy = PROC_GRID_SIZE / 2;
    grid[sy][sx].used = true;
    grid[sy][sx].type = InitialRoom;
    grid[sy][sx].dist = 0;

    int qx[64];
    int qy[64];
    int qhead = 0;
    int qtail = 0;
    qx[qtail] = sx;
    qy[qtail] = sy;
    qtail++;

    int placed = 1;
    int guard = 0;
    while (placed < target_rooms && guard < 256)
    {
        guard++;
        if (qhead >= qtail)
        {
            qhead = 0;
            qtail = 0;
            for (int y = 0; y < PROC_GRID_SIZE; y++)
            {
                for (int x = 0; x < PROC_GRID_SIZE; x++)
                {
                    if (grid[y][x].used && qtail < 64)
                    {
                        qx[qtail] = x;
                        qy[qtail] = y;
                        qtail++;
                    }
                }
            }
        }

        int cx = qx[qhead];
        int cy = qy[qhead];
        qhead++;

        int order[4] = {0, 1, 2, 3};
        for (int i = 3; i > 0; i--)
        {
            int j = (int)(ProcNextRand(&rng) % (unsigned int)(i + 1));
            int tmp = order[i];
            order[i] = order[j];
            order[j] = tmp;
        }

        for (int i = 0; i < 4 && placed < target_rooms; i++)
        {
            int d = order[i];
            int nx = cx + dx[d];
            int ny = cy + dy[d];
            if (nx < 0 || nx >= PROC_GRID_SIZE || ny < 0 || ny >= PROC_GRID_SIZE)
            {
                continue;
            }
            if (grid[ny][nx].used)
            {
                continue;
            }
            if (ProcCountNeighbors(grid, nx, ny) > 1)
            {
                continue;
            }
            if (placed > 2 && (ProcNextRand(&rng) % 100u) >= 58u)
            {
                continue;
            }

            grid[ny][nx].used = true;
            grid[ny][nx].type = CommonRoom;
            grid[ny][nx].dist = grid[cy][cx].dist + 1;
            placed++;
            if (qtail < 64)
            {
                qx[qtail] = nx;
                qy[qtail] = ny;
                qtail++;
            }
        }
    }

    int leaf_x[64];
    int leaf_y[64];
    int leaf_count = 0;
    for (int y = 0; y < PROC_GRID_SIZE; y++)
    {
        for (int x = 0; x < PROC_GRID_SIZE; x++)
        {
            if (grid[y][x].used && !(x == sx && y == sy) && ProcCountNeighbors(grid, x, y) == 1)
            {
                leaf_x[leaf_count] = x;
                leaf_y[leaf_count] = y;
                leaf_count++;
            }
        }
    }

    int boss_idx = -1;
    int best_dist = -1;
    for (int i = 0; i < leaf_count; i++)
    {
        int d = grid[leaf_y[i]][leaf_x[i]].dist;
        if (d > best_dist)
        {
            best_dist = d;
            boss_idx = i;
        }
    }
    if (boss_idx >= 0)
    {
        grid[leaf_y[boss_idx]][leaf_x[boss_idx]].type = BossRoom;
        leaf_x[boss_idx] = leaf_x[leaf_count - 1];
        leaf_y[boss_idx] = leaf_y[leaf_count - 1];
        leaf_count--;
    }
    else
    {
        ProcPlaceSpecialFallback(grid, BossRoom, &rng);
    }

    for (int i = leaf_count - 1; i > 0; i--)
    {
        int j = (int)(ProcNextRand(&rng) % (unsigned int)(i + 1));
        int tx = leaf_x[i];
        int ty = leaf_y[i];
        leaf_x[i] = leaf_x[j];
        leaf_y[i] = leaf_y[j];
        leaf_x[j] = tx;
        leaf_y[j] = ty;
    }

    const RoomType specials[4] = {BonusRoom, StoreRoom, CurseRoom, Library};
    int leaf_cursor = 0;
    for (int s = 0; s < 4; s++)
    {
        if (leaf_cursor < leaf_count)
        {
            grid[leaf_y[leaf_cursor]][leaf_x[leaf_cursor]].type = specials[s];
            leaf_cursor++;
        }
        else
        {
            ProcPlaceSpecialFallback(grid, specials[s], &rng);
        }
    }

    int secret_x = -1;
    int secret_y = -1;
    int best_adj = 0;
    for (int y = 0; y < PROC_GRID_SIZE; y++)
    {
        for (int x = 0; x < PROC_GRID_SIZE; x++)
        {
            if (grid[y][x].used)
            {
                continue;
            }
            int adj = 0;
            bool touches_boss = false;
            for (int d = 0; d < 4; d++)
            {
                int nx = x + dx[d];
                int ny = y + dy[d];
                if (nx >= 0 && nx < PROC_GRID_SIZE && ny >= 0 && ny < PROC_GRID_SIZE && grid[ny][nx].used)
                {
                    if (grid[ny][nx].type == BossRoom)
                    {
                        touches_boss = true;
                        break;
                    }
                    adj++;
                }
            }
            if (!touches_boss && adj > best_adj)
            {
                best_adj = adj;
                secret_x = x;
                secret_y = y;
            }
        }
    }
    if (secret_x >= 0 && secret_y >= 0)
    {
        grid[secret_y][secret_x].used = true;
        grid[secret_y][secret_x].type = HideRoom;
    }

    Map* target_map = calloc(1, sizeof(Map));
    map = target_map;

    grid[sy][sx].room = CreateScriptedInitialRoom(target_map, floor_index);

    int max_patterns = (floor_index == 1) ? 6 : ((floor_index == 2) ? 7 : 9);
    int last_pattern = -1;

    for (int y = 0; y < PROC_GRID_SIZE; y++)
    {
        for (int x = 0; x < PROC_GRID_SIZE; x++)
        {
            if (!grid[y][x].used || (x == sx && y == sy))
            {
                continue;
            }
            switch (grid[y][x].type)
            {
            case BonusRoom:
                grid[y][x].room = CreateScriptedBonusRoom(target_map, floor_index);
                break;
            case StoreRoom:
                grid[y][x].room = CreateScriptedStoreRoom(target_map, floor_index);
                break;
            case CurseRoom:
                grid[y][x].room = CreateScriptedCurseRoom(target_map, floor_index);
                break;
            case Library:
                grid[y][x].room = CreateScriptedLibraryRoom(target_map, floor_index, (int)(ProcNextRand(&rng) % 2u) + 1);
                break;
            case HideRoom:
                grid[y][x].room = CreateScriptedHideRoom(target_map, floor_index, (int)(ProcNextRand(&rng) % 2u) + 1);
                break;
            case BossRoom:
                grid[y][x].room = CreateScriptedBossRoom(target_map, floor_index);
                break;
            default:
            {
                int pat = (int)(ProcNextRand(&rng) % (unsigned int)max_patterns) + 1;
                if (pat == last_pattern)
                {
                    pat = (pat % max_patterns) + 1;
                }
                last_pattern = pat;
                grid[y][x].room = CreateScriptedCommonRoom(target_map, floor_index, pat);
                break;
            }
            }
        }
    }

    for (int y = 0; y < PROC_GRID_SIZE; y++)
    {
        for (int x = 0; x < PROC_GRID_SIZE; x++)
        {
            if (!grid[y][x].used || grid[y][x].room == NULL)
            {
                continue;
            }
            for (int d = 0; d < 4; d++)
            {
                if (d != 1 && d != 3)
                {
                    continue;
                }
                int nx = x + dx[d];
                int ny = y + dy[d];
                if (nx < 0 || nx >= PROC_GRID_SIZE || ny < 0 || ny >= PROC_GRID_SIZE)
                {
                    continue;
                }
                if (!grid[ny][nx].used || grid[ny][nx].room == NULL)
                {
                    continue;
                }
                RoomType ta = grid[y][x].type;
                RoomType tb = grid[ny][nx].type;
                if ((ta == BossRoom && tb == HideRoom) || (ta == HideRoom && tb == BossRoom))
                {
                    continue;
                }
                DoorType door_type = ProcDoorBetween(ta, tb);
                ConnectRooms(grid[y][x].room, grid[ny][nx].room, dirs[d], door_type, floor_index);
            }
        }
    }

    return target_map;
}

void CreateMap1()
{
    map1 = CreateProceduralFloor(1);
}

static void CreateMap2Original(void)
{
    map2 = calloc(1,sizeof(Map));
    map = map2;
    Room *InitialRoom2 = CreateInitialRoom(2,map2);
    Room *CommonRoom7 = CreateCommonRoom(7,map2);
    Room *CommonRoom8 = CreateCommonRoom(8,map2);
    Room *CommonRoom9 = CreateCommonRoom(9,map2);
    Room *CommonRoom10 = CreateCommonRoom(10,map2);
    Room *CommonRoom11 = CreateCommonRoom(11,map2);
    Room *CommonRoom12 = CreateCommonRoom(12,map2);
    Room *CommonRoom13 = CreateCommonRoom(13,map2);
    Room *BonusRoom3 = CreateBonusRoom(3,map2);
    Room *StoreRoom2 = CreateStoreRoom(2,map2);
    Room *CurseRoom2 = CreateCurseRoom(2,map2);
    Room *BossRoom2 = CreateBossRoom(2,map2);
    Room *HideRoom2 = CreateHideRoom(2,map2);
    Room *Library2 = CreateLibrary(2,map2);
    StoreRoom2->L = InitialRoom2;
    InitialRoom2->R = StoreRoom2;
    InitialRoom2->U = CommonRoom9;
    CommonRoom9->D = InitialRoom2;
    InitialRoom2->L = CommonRoom7;
    CommonRoom7->R = InitialRoom2;
    CommonRoom7->L = CommonRoom8;
    CommonRoom8->R = CommonRoom7;
    CommonRoom7->U = HideRoom2;
    HideRoom2->D = CommonRoom7;
    CommonRoom8->L = BonusRoom3;
    BonusRoom3->R = CommonRoom8;
    CommonRoom9->L = HideRoom2;
    HideRoom2->R = CommonRoom9;
    CommonRoom9->U = CommonRoom10;
    CommonRoom10->D = CommonRoom9;
    CommonRoom10->L = CommonRoom12;
    CommonRoom12->R = CommonRoom10;
    CommonRoom10->U = CommonRoom11;
    CommonRoom11->D = CommonRoom10;
    CommonRoom11->U = CurseRoom2;
    CurseRoom2->D = CommonRoom11;
    CommonRoom11->R = Library2;
    Library2->L = CommonRoom11;
    CommonRoom12->D = HideRoom2;
    HideRoom2->U = CommonRoom12;
    CommonRoom12->L = CommonRoom13;
    CommonRoom13->R = CommonRoom12;
    CommonRoom13->D = BossRoom2;
    BossRoom2->U = CommonRoom13;
}

static void CreateMap2VariantA(void)
{
    map2 = calloc(1, sizeof(Map));
    map = map2;

    Room* start = CreateScriptedInitialRoom(map2, 2);
    Room* common1 = CreateScriptedCommonRoom(map2, 2, 1);
    Room* common2 = CreateScriptedCommonRoom(map2, 2, 2);
    Room* common3 = CreateScriptedCommonRoom(map2, 2, 5);
    Room* common4 = CreateScriptedCommonRoom(map2, 2, 3);
    Room* common5 = CreateScriptedCommonRoom(map2, 2, 6);
    Room* common6 = CreateScriptedCommonRoom(map2, 2, 7);
    Room* bonus = CreateScriptedBonusRoom(map2, 2);
    Room* store = CreateScriptedStoreRoom(map2, 2);
    Room* curse = CreateScriptedCurseRoom(map2, 2);
    Room* hide = CreateScriptedHideRoom(map2, 2, 1);
    Room* library = CreateScriptedLibraryRoom(map2, 2, 1);
    Room* boss = CreateScriptedBossRoom(map2, 2);

    ConnectRooms(start, common1, U, CommonDoor, 2);
    ConnectRooms(common1, common2, U, CommonDoor, 2);
    ConnectRooms(common2, common3, U, CommonDoor, 2);
    ConnectRooms(common3, curse, U, CurseDoor, 2);
    ConnectRooms(common2, library, R, CommonDoor, 2);
    ConnectRooms(start, common4, L, CommonDoor, 2);
    ConnectRooms(common4, bonus, L, CommonDoor, 2);
    ConnectRooms(common4, hide, U, HideDoor, 2);
    ConnectRooms(start, common5, R, CommonDoor, 2);
    ConnectRooms(common5, store, U, StoreDoor, 2);
    ConnectRooms(common5, common6, R, CommonDoor, 2);
    ConnectRooms(common6, boss, R, BossDoor, 2);
}

static void CreateMap2VariantB(void)
{
    map2 = calloc(1, sizeof(Map));
    map = map2;

    Room* start = CreateScriptedInitialRoom(map2, 2);
    Room* common1 = CreateScriptedCommonRoom(map2, 2, 3);
    Room* common2 = CreateScriptedCommonRoom(map2, 2, 5);
    Room* common3 = CreateScriptedCommonRoom(map2, 2, 2);
    Room* common4 = CreateScriptedCommonRoom(map2, 2, 4);
    Room* common5 = CreateScriptedCommonRoom(map2, 2, 6);
    Room* common6 = CreateScriptedCommonRoom(map2, 2, 7);
    Room* bonus = CreateScriptedBonusRoom(map2, 2);
    Room* store = CreateScriptedStoreRoom(map2, 2);
    Room* curse = CreateScriptedCurseRoom(map2, 2);
    Room* hide = CreateScriptedHideRoom(map2, 2, 1);
    Room* library = CreateScriptedLibraryRoom(map2, 2, 1);
    Room* boss = CreateScriptedBossRoom(map2, 2);

    ConnectRooms(start, common1, L, CommonDoor, 2);
    ConnectRooms(common1, bonus, L, CommonDoor, 2);
    ConnectRooms(start, common2, U, CommonDoor, 2);
    ConnectRooms(common2, hide, L, HideDoor, 2);
    ConnectRooms(common2, common3, U, CommonDoor, 2);
    ConnectRooms(common3, curse, U, CurseDoor, 2);
    ConnectRooms(common2, common4, R, CommonDoor, 2);
    ConnectRooms(common4, library, U, CommonDoor, 2);
    ConnectRooms(common4, common5, R, CommonDoor, 2);
    ConnectRooms(common5, boss, D, BossDoor, 2);
    ConnectRooms(start, store, R, StoreDoor, 2);
    ConnectRooms(start, common6, D, CommonDoor, 2);
}

void CreateMap2()
{
    map2 = CreateProceduralFloor(2);
}

static void CreateMap3Original(void)
{
    map3 = calloc(1,sizeof(Map));
    map = map3;
    Room *InitialRoom3 = CreateInitialRoom(3,map3);
    Room *CommonRoom14 = CreateCommonRoom(14,map3);
    Room *CommonRoom15 = CreateCommonRoom(15,map3);
    Room *CommonRoom16 = CreateCommonRoom(16,map3);
    Room *CommonRoom17 = CreateCommonRoom(17,map3);
    Room *CommonRoom18 = CreateCommonRoom(18,map3);
    Room *CommonRoom19 = CreateCommonRoom(19,map3);
    Room *CommonRoom20 = CreateCommonRoom(20,map3);
    Room *CommonRoom21 = CreateCommonRoom(21,map3);
    Room *CommonRoom22 = CreateCommonRoom(22,map3);
    Room *BonusRoom4 = CreateBonusRoom(4,map3);
    Room *StoreRoom3 = CreateStoreRoom(3,map3);
    Room *CurseRoom3 = CreateCurseRoom(3,map3);
    Room *BossRoom3 = CreateBossRoom(3,map3);
    Room *HideRoom3 = CreateHideRoom(3,map3);
    Room *HideRoom4 = CreateHideRoom(4,map3);
    Room *Library3 = CreateLibrary(3,map3);
    Room *Library4 = CreateLibrary(4,map3);
    InitialRoom3->D = CurseRoom3;
    CurseRoom3->U = InitialRoom3;
    InitialRoom3->L = CommonRoom14;
    CommonRoom14->R = InitialRoom3;
    CommonRoom14->L = CommonRoom15;
    CommonRoom15->R = CommonRoom14;
    CommonRoom14->U = HideRoom3;
    HideRoom3->D = CommonRoom14;
    InitialRoom3->U = CommonRoom16;
    CommonRoom16->D = InitialRoom3;
    CommonRoom16->L = HideRoom3;
    HideRoom3->R = CommonRoom16;
    CommonRoom16->U = CommonRoom17;
    CommonRoom17->D = CommonRoom16;
    CommonRoom17->U = StoreRoom3;
    StoreRoom3->D = CommonRoom17;
    CommonRoom17->L = CommonRoom18;
    CommonRoom18->R = CommonRoom17;
    CommonRoom18->D = HideRoom3;
    HideRoom3->U = CommonRoom18;
    InitialRoom3->R = CommonRoom19;
    CommonRoom19->L = InitialRoom3;
    CommonRoom19->D = Library3;
    Library3->U = CommonRoom19;
    Library3->R = HideRoom4;
    HideRoom4->L = Library3;
    CommonRoom19->R = CommonRoom20;
    CommonRoom20->L = CommonRoom19;
    CommonRoom20->U = Library4;
    Library4->D = CommonRoom20;
    CommonRoom20->D = HideRoom4;
    HideRoom4->U = CommonRoom20;
    CommonRoom20->R = CommonRoom21;
    CommonRoom21->L = CommonRoom20;
    CommonRoom21->R = BonusRoom4;
    BonusRoom4->L = CommonRoom21;
    CommonRoom21->D = CommonRoom22;
    CommonRoom22->U = CommonRoom21;
    CommonRoom22->L = HideRoom4;
    HideRoom4->R = CommonRoom22;
    CommonRoom22->D = BossRoom3;
    BossRoom3->U = CommonRoom22;
}

static void CreateMap3VariantA(void)
{
    map3 = calloc(1, sizeof(Map));
    map = map3;

    Room* start = CreateScriptedInitialRoom(map3, 3);
    Room* common1 = CreateScriptedCommonRoom(map3, 3, 1);
    Room* common2 = CreateScriptedCommonRoom(map3, 3, 2);
    Room* common3 = CreateScriptedCommonRoom(map3, 3, 4);
    Room* common4 = CreateScriptedCommonRoom(map3, 3, 5);
    Room* common5 = CreateScriptedCommonRoom(map3, 3, 3);
    Room* common6 = CreateScriptedCommonRoom(map3, 3, 6);
    Room* common7 = CreateScriptedCommonRoom(map3, 3, 7);
    Room* common8 = CreateScriptedCommonRoom(map3, 3, 8);
    Room* bonus = CreateScriptedBonusRoom(map3, 3);
    Room* store = CreateScriptedStoreRoom(map3, 3);
    Room* curse = CreateScriptedCurseRoom(map3, 3);
    Room* hide1 = CreateScriptedHideRoom(map3, 3, 1);
    Room* hide2 = CreateScriptedHideRoom(map3, 3, 2);
    Room* library1 = CreateScriptedLibraryRoom(map3, 3, 1);
    Room* library2 = CreateScriptedLibraryRoom(map3, 3, 2);
    Room* boss = CreateScriptedBossRoom(map3, 3);

    ConnectRooms(start, common1, U, CommonDoor, 3);
    ConnectRooms(common1, common2, U, CommonDoor, 3);
    ConnectRooms(common2, store, U, StoreDoor, 3);
    ConnectRooms(common2, common3, L, CommonDoor, 3);
    ConnectRooms(common3, hide1, D, HideDoor, 3);
    ConnectRooms(common2, common4, R, CommonDoor, 3);
    ConnectRooms(common4, library1, U, CommonDoor, 3);
    ConnectRooms(start, common5, R, CommonDoor, 3);
    ConnectRooms(common5, common6, R, CommonDoor, 3);
    ConnectRooms(common6, bonus, R, CommonDoor, 3);
    ConnectRooms(common6, library2, U, CommonDoor, 3);
    ConnectRooms(common6, hide2, D, HideDoor, 3);
    ConnectRooms(common6, common7, R, CommonDoor, 3);
    ConnectRooms(common7, boss, D, BossDoor, 3);
    ConnectRooms(start, common8, L, CommonDoor, 3);
    ConnectRooms(start, curse, D, CurseDoor, 3);
}

static void CreateMap3VariantB(void)
{
    map3 = calloc(1, sizeof(Map));
    map = map3;

    Room* start = CreateScriptedInitialRoom(map3, 3);
    Room* common1 = CreateScriptedCommonRoom(map3, 3, 1);
    Room* common2 = CreateScriptedCommonRoom(map3, 3, 2);
    Room* common3 = CreateScriptedCommonRoom(map3, 3, 3);
    Room* common4 = CreateScriptedCommonRoom(map3, 3, 5);
    Room* common5 = CreateScriptedCommonRoom(map3, 3, 7);
    Room* common6 = CreateScriptedCommonRoom(map3, 3, 4);
    Room* common7 = CreateScriptedCommonRoom(map3, 3, 6);
    Room* common8 = CreateScriptedCommonRoom(map3, 3, 9);
    Room* bonus = CreateScriptedBonusRoom(map3, 3);
    Room* store = CreateScriptedStoreRoom(map3, 3);
    Room* curse = CreateScriptedCurseRoom(map3, 3);
    Room* hide1 = CreateScriptedHideRoom(map3, 3, 1);
    Room* hide2 = CreateScriptedHideRoom(map3, 3, 2);
    Room* library1 = CreateScriptedLibraryRoom(map3, 3, 1);
    Room* library2 = CreateScriptedLibraryRoom(map3, 3, 2);
    Room* boss = CreateScriptedBossRoom(map3, 3);

    ConnectRooms(start, common1, U, CommonDoor, 3);
    ConnectRooms(common1, common2, U, CommonDoor, 3);
    ConnectRooms(common2, library1, U, CommonDoor, 3);
    ConnectRooms(common2, hide1, L, HideDoor, 3);
    ConnectRooms(start, common3, R, CommonDoor, 3);
    ConnectRooms(common3, common4, R, CommonDoor, 3);
    ConnectRooms(common4, bonus, U, CommonDoor, 3);
    ConnectRooms(common4, library2, D, CommonDoor, 3);
    ConnectRooms(common4, common5, R, CommonDoor, 3);
    ConnectRooms(common5, common8, R, CommonDoor, 3);
    ConnectRooms(common8, boss, D, BossDoor, 3);
    ConnectRooms(start, common6, L, CommonDoor, 3);
    ConnectRooms(common6, common7, L, CommonDoor, 3);
    ConnectRooms(common7, curse, U, CurseDoor, 3);
    ConnectRooms(common7, hide2, D, HideDoor, 3);
    ConnectRooms(start, store, D, StoreDoor, 3);
}

void CreateMap3()
{
    map3 = CreateProceduralFloor(3);
}

void CreateMap4()
{
    map4 = calloc(1,sizeof(Map));
    Room *EndRoom = CreateEndRoom(1,map4);
}

bool IsEmptyMap(Map* MAP)
{
    return MAP->head == NULL;
}

void AppendRoom(Map* MAP,Room* ROOM)
{
    if(IsEmptyMap(MAP))
    {
        MAP->head = ROOM;
        MAP->tail = ROOM;
        ROOM->next = NULL;
    }else
    {
        MAP->tail->next = ROOM;
        MAP->tail = ROOM;
        ROOM->next = NULL;
    }
}

void FreeMap(Map* MAP)
{
    if (MAP == NULL)return;
    Room *ROOM = MAP->head;
    while (ROOM != NULL)
    {
        Room *temp = ROOM;
        ROOM = ROOM->next;
        FreeRoom(temp);
    }
    free(MAP);
}

Room* CreateCommonRoom(int type,Map* MAP)
{
    Room *ROOM = (Room*)calloc(1,sizeof(Room));
    ROOM->type = CommonRoom;
    ROOM->IsVisible = true;
    ROOM->RoomWidth = COMMON_ROOM_WIDTH;
    ROOM->RoomHeight = COMMON_ROOM_HEIGHT;
    ROOM->D = NULL;
    ROOM->U = NULL;
    ROOM->L = NULL;
    ROOM->R = NULL;
    ROOM->bonus = true;
    ROOM->Squares = calloc(ROOM->RoomHeight, sizeof(*ROOM->Squares));
    switch (type)
    {
    case 1:
        CreateSquares(ROOM,CommonRoom1Squares);
        CreateEntities(ROOM,CommonRoom1Entities);
        break;
    case 2:
        CreateSquares(ROOM,CommonRoom2Squares);
        CreateEntities(ROOM,CommonRoom2Entities);
        break;
    case 3:
        CreateSquares(ROOM,CommonRoom3Squares);
        CreateEntities(ROOM,CommonRoom3Entities);
        break;
    case 4:
        CreateSquares(ROOM,CommonRoom4Squares);
        CreateEntities(ROOM,CommonRoom4Entities);
        break;
    case 5:
        CreateSquares(ROOM,CommonRoom5Squares);
        CreateEntities(ROOM,CommonRoom5Entities);
        break;
    case 6:
        CreateSquares(ROOM,CommonRoom6Squares);
        CreateEntities(ROOM,CommonRoom6Entities);
        break;
    case 7:
        CreateSquares(ROOM,CommonRoom7Squares);
        CreateEntities(ROOM,CommonRoom7Entities);
        break;
    case 8:
        CreateSquares(ROOM,CommonRoom8Squares);
        CreateEntities(ROOM,CommonRoom8Entities);
        break;
    case 9:
        CreateSquares(ROOM,CommonRoom9Squares);
        CreateEntities(ROOM,CommonRoom9Entities);
        break;
    case 10:
        CreateSquares(ROOM,CommonRoom10Squares);
        CreateEntities(ROOM,CommonRoom10Entities);
        break;
    case 11:
        CreateSquares(ROOM,CommonRoom11Squares);
        CreateEntities(ROOM,CommonRoom11Entities);
        break;
    case 12:
        CreateSquares(ROOM,CommonRoom12Squares);
        CreateEntities(ROOM,CommonRoom12Entities);
        break;
    case 13:
        CreateSquares(ROOM,CommonRoom13Squares);
        CreateEntities(ROOM,CommonRoom13Entities);
        break;
    case 14:
        CreateSquares(ROOM,CommonRoom14Squares);
        CreateEntities(ROOM,CommonRoom14Entities);
        break;
    case 15:
        CreateSquares(ROOM,CommonRoom15Squares);
        CreateEntities(ROOM,CommonRoom15Entities);
        break;
    case 16:
        CreateSquares(ROOM,CommonRoom16Squares);
        CreateEntities(ROOM,CommonRoom16Entities);
        break;
    case 17:
        CreateSquares(ROOM,CommonRoom17Squares);
        CreateEntities(ROOM,CommonRoom17Entities);
        break;
    case 18:
        CreateSquares(ROOM,CommonRoom18Squares);
        CreateEntities(ROOM,CommonRoom18Entities);
        break;
    case 19:
        CreateSquares(ROOM,CommonRoom19Squares);
        CreateEntities(ROOM,CommonRoom19Entities);
        break;
    case 20:
        CreateSquares(ROOM,CommonRoom20Squares);
        CreateEntities(ROOM,CommonRoom20Entities);
        break;
    case 21:
        CreateSquares(ROOM,CommonRoom21Squares);
        CreateEntities(ROOM,CommonRoom21Entities);
        break;
    case 22:
        CreateSquares(ROOM,CommonRoom22Squares);
        CreateEntities(ROOM,CommonRoom22Entities);
        break;
    default:
        break;
    }
    ROOM->IsExistMonster = true;
    AppendRoom(MAP,ROOM);
    return ROOM;
}

void UpdateRoom()
{
    if (IsUpdateRoom)
    {
        room = NextRoom;
        NextRoom = NULL;
        IsUpdateRoom = false;
        if (room != NULL)
        {
            room->IsVisited = true;
            if (room->type == HideRoom)
            {
                room->IsVisible = true;
            }
        }
        AudioPlaySfx(SFX_DOOR);
        if (CardDamage)
        {
            player->DamageValue -= CardDamage;
            CardDamage = 0;
        }
        if (CardMoveSpeed)
        {
            player->MoveSpeedLimit -= CardMoveSpeed;
            CardMoveSpeed = 0;
        }
    }
}

void CreateSquares(Room* ROOM,SquareType (*Room)[COMMON_ROOM_WIDTH][2])
{
    if (ROOM->Squares == NULL)return;
    for (int i = 0;i < ROOM-> RoomHeight ;i++)
    {
        ROOM->Squares[i] = calloc(ROOM->RoomWidth, sizeof(*ROOM->Squares[i]));
        for (int j = 0 ; j < ROOM-> RoomWidth ; j++)
        {
            if (Room[i][j][0] == wall)
            {
                ROOM->Squares[i][j].type = wall;
                if (Room[i][j][1] == CommonWall)
                {
                    ROOM->Squares[i][j].DetailType = CommonWall;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/wall1.png");
                }else if (Room[i][j][1] == CommonWall1)
                {
                    ROOM->Squares[i][j].DetailType = CommonWall1;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/wall2.png");
                }else if (Room[i][j][1] == CommonWall2)
                {
                    ROOM->Squares[i][j].DetailType = CommonWall2;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/wall3.png");
                }else if (Room[i][j][1] == BonusRoomWall)
                {
                    ROOM->Squares[i][j].DetailType = BonusRoomWall;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/BonusRoomWall.png");
                }else if (Room[i][j][1] == CurseRoomWall)
                {
                    ROOM->Squares[i][j].DetailType = CurseRoomWall;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/CurseRoomWall.png");
                }else if (Room[i][j][1] == StoreRoomWall)
                {
                    ROOM->Squares[i][j].DetailType = StoreRoomWall;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/StoreRoomWall.png");
                }else if (Room[i][j][1] == HideRoomWall)
                {
                    ROOM->Squares[i][j].DetailType = HideRoomWall;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/HideRoomWall.png");
                }
            }else if (Room[i][j][0] == Floor)
            {
                ROOM->Squares[i][j].type = Floor;
                ROOM->Squares[i][j].IsReach = true;
                if (Room[i][j][1] == CommonFloor)
                {
                    ROOM->Squares[i][j].DetailType = CommonFloor;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/CommonFloor.png");
                }else if (Room[i][j][1] == CommonFloor1)
                {
                    ROOM->Squares[i][j].DetailType = CommonFloor1;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/CommonFloor0.png");
                }else if (Room[i][j][1] == CommonFloor2)
                {
                    ROOM->Squares[i][j].DetailType = CommonFloor2;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/CommonFloor3.png");
                }else if (Room[i][j][1] == CommonFloor3)
                {
                    ROOM->Squares[i][j].DetailType = CommonFloor3;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/CommonFloor4.png");
                }else if (Room[i][j][1] == CurseRoomFloor)
                {
                    ROOM->Squares[i][j].DetailType = CurseRoomFloor;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/CurseRoomFloor.png");
                }else if (Room[i][j][1] == StoreRoomFloor)
                {
                    ROOM->Squares[i][j].DetailType = StoreRoomFloor;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/StoreRoomFloor.png");
                }else if (Room[i][j][1] == HideRoomFloor)
                {
                    ROOM->Squares[i][j].DetailType = HideRoomFloor;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/HideRoomFloor.png");
                }else if (Room[i][j][1] == BossRoomFloor)
                {
                    ROOM->Squares[i][j].DetailType = BossRoomFloor;
                    if (!(rand()%3))
                    {
                        ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/BossRoomFloor.png");
                    }else
                    {
                        ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/CommonFloor1.png");
                    }
                }
            }else if (Room[i][j][0] == Door)
            {
                ROOM->Squares[i][j].type = Door;
                if (Room[i][j][1] == CommonDoor)
                {
                    ROOM->Squares[i][j].DetailType = CommonDoor;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/CommonDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == KeyDoor)
                {
                    ROOM->Squares[i][j].DetailType = KeyDoor;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/KeyDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == GoldenDoor)
                {
                    ROOM->Squares[i][j].DetailType = GoldenDoor;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/GoldenDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == StoreDoor)
                {
                    ROOM->Squares[i][j].DetailType = StoreDoor;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/StoreDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == CurseDoor)
                {
                    ROOM->Squares[i][j].DetailType = CurseDoor;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/CurseDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if(Room[i][j][1] == BossDoor)
                {
                    ROOM->Squares[i][j].DetailType = BossDoor;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/BossDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == HideDoor)
                {
                    ROOM->Squares[i][j].DetailType = HideDoor;
                    switch (ROOM->type)
                    {
                    case HideRoom:
                        ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/HideRoomWall.png");
                        break;
                    case CommonRoom:
                    case Library:
                        if (map == map1)
                        {
                            ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/wall1.png");
                        }else if (map == map2)
                        {
                            ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/wall2.png");
                        }else if (map == map3)
                        {
                            ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/wall3.png");
                        }
                        break;
                    case BonusRoom:
                        ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/BonusRoomWall.png");
                        break;
                    case CurseRoom:
                        ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/CurseRoomWall.png");
                        break;
                    case StoreRoom:
                        ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/StoreRoomWall.png");
                        break;
                    default:
                        break;
                    }
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == Portal)
                {
                    ROOM->Squares[i][j].DetailType = Portal;
                    ROOM->Squares[i][j].surface = AssetLoadSurface("./external/image/BossRoomFloor.png");
                    ROOM->Squares[i][j].IsReach = true;
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }
            }else if (Room[i][j][0] == hole)
            {
                if (Room[i][j][1] == 0)
                {
                    ROOM->Squares[i][j].DetailType = 0;
                    ROOM->Squares[i][j].surface = NULL;
                    ROOM->Squares[i][j].IsReach = false;
                }
            }
            ROOM->Squares[i][j].x = j;
            ROOM->Squares[i][j].y = i;
        }
    }
}

Room* CreateBonusRoom(int type,Map* MAP)
{
    Room* ROOM = (Room*)calloc(1,sizeof(Room));
    ROOM->type = BonusRoom;
    ROOM->IsVisible = true;
    ROOM->RoomWidth = COMMON_ROOM_WIDTH;
    ROOM->RoomHeight = COMMON_ROOM_HEIGHT;
    ROOM->D = NULL;
    ROOM->U = NULL;
    ROOM->L = NULL;
    ROOM->R = NULL;
    ROOM->Squares = calloc(ROOM->RoomHeight, sizeof(*ROOM->Squares));
    if (type == 1)
    {
        CreateSquares(ROOM,BonusRoom1Squares);
        CreateEntities(ROOM,BonusRoom1Entities);
    }else if (type == 2)
    {
        CreateSquares(ROOM,BonusRoom2Squares);
        CreateEntities(ROOM,BonusRoom2Entities);
    }else if (type == 3)
    {
        CreateSquares(ROOM,BonusRoom3Squares);
        CreateEntities(ROOM,BonusRoom3Entities);
    }else if (type == 4)
    {
        CreateSquares(ROOM,BonusRoom4Squares);
        CreateEntities(ROOM,BonusRoom4Entities);
    }
    AppendRoom(MAP,ROOM);
    return ROOM;
}

Room* CreateStoreRoom(int type,Map* MAP)
{
    Room* ROOM = (Room*)calloc(1,sizeof(Room));
    ROOM->type = StoreRoom;
    ROOM->IsVisible = true;
    ROOM->RoomWidth = COMMON_ROOM_WIDTH;
    ROOM->RoomHeight = COMMON_ROOM_HEIGHT;
    ROOM->D = NULL;
    ROOM->U = NULL;
    ROOM->L = NULL;
    ROOM->R = NULL;
    ROOM->Squares = calloc(ROOM->RoomHeight, sizeof(*ROOM->Squares));
    if (type == 1)
    {
        CreateSquares(ROOM,StoreRoom1Squares);
        CreateEntities(ROOM,StoreRoom1Entities);
    }else  if (type == 2)
    {
        CreateSquares(ROOM,StoreRoom2Squares);
        CreateEntities(ROOM,StoreRoom2Entities);
    }else if (type == 3)
    {
        CreateSquares(ROOM,StoreRoom3Squares);
        CreateEntities(ROOM,StoreRoom3Entities);
    }
    AppendRoom(MAP,ROOM);
    return ROOM;
}

Room* CreateCurseRoom(int type,Map* MAP)
{
    Room* ROOM = (Room*)calloc(1,sizeof(Room));
    ROOM->type = CurseRoom;
    ROOM->IsVisible = true;
    ROOM->RoomWidth = COMMON_ROOM_WIDTH;
    ROOM->RoomHeight = COMMON_ROOM_HEIGHT;
    ROOM->D = NULL;
    ROOM->U = NULL;
    ROOM->L = NULL;
    ROOM->R = NULL;
    ROOM->Squares = calloc(ROOM->RoomHeight, sizeof(*ROOM->Squares));
    if (type == 1)
    {
        CreateSquares(ROOM,CurseRoom1Squares);
        CreateEntities(ROOM,CurseRoom1Entities);
    }else  if (type == 2)
    {
        CreateSquares(ROOM,CurseRoom2Squares);
        CreateEntities(ROOM,CurseRoom2Entities);
    }else if (type == 3)
    {
        CreateSquares(ROOM,CurseRoom3Squares);
        CreateEntities(ROOM,CurseRoom3Entities);
    }
    AppendRoom(MAP,ROOM);
    return ROOM;
}

Room* CreateBossRoom(int type,Map* MAP)
{
    Room* ROOM = (Room*)calloc(1,sizeof(Room));
    ROOM->type = BossRoom;
    ROOM->IsVisible = true;
    ROOM->RoomWidth = COMMON_ROOM_WIDTH;
    ROOM->RoomHeight = COMMON_ROOM_HEIGHT;
    ROOM->D = NULL;
    ROOM->U = NULL;
    ROOM->L = NULL;
    ROOM->R = NULL;
    ROOM->Squares = calloc(ROOM->RoomHeight, sizeof(*ROOM->Squares));
    if (type == 1)
    {
        CreateBoss(FlyDuke,ROOM);
        CreateSquares(ROOM,BossRoom1Squares);
        CreateEntities(ROOM,BossRoom1Entities);
    }else if (type == 2)
    {
        CreateBoss(Monstro,ROOM);
        CreateSquares(ROOM,BossRoom2Squares);
        CreateEntities(ROOM,BossRoom2Entities);
    }else if (type == 3)
    {
        CreateBoss(Gurdy,ROOM);
        CreateSquares(ROOM,BossRoom3Squares);
        CreateEntities(ROOM,BossRoom3Entities);
    }
    ROOM->bonus = true;
    AppendRoom(MAP,ROOM);
    return ROOM;
}

Room* CreateHideRoom(int type,Map* MAP)
{
    Room* ROOM = (Room*)calloc(1,sizeof(Room));
    ROOM->type = HideRoom;
    ROOM->IsVisible = false;
    ROOM->RoomWidth = COMMON_ROOM_WIDTH;
    ROOM->RoomHeight = COMMON_ROOM_HEIGHT;
    ROOM->D = NULL;
    ROOM->U = NULL;
    ROOM->L = NULL;
    ROOM->R = NULL;
    ROOM->Squares = calloc(ROOM->RoomHeight, sizeof(*ROOM->Squares));
    if (type == 1)
    {
        CreateSquares(ROOM,HideRoom1Squares);
        CreateEntities(ROOM,HideRoom1Entities);
    }else if (type == 2)
    {
        CreateSquares(ROOM,HideRoom2Squares);
        CreateEntities(ROOM,HideRoom2Entities);
    }else if (type == 3)
    {
        CreateSquares(ROOM,HideRoom3Squares);
        CreateEntities(ROOM,HideRoom3Entities);
    }else if (type == 4)
    {
        CreateSquares(ROOM,HideRoom4Squares);
        CreateEntities(ROOM,HideRoom4Entities);
    }
    AppendRoom(MAP,ROOM);
    return ROOM;
}

Room* CreateLibrary(int type,Map* MAP)
{
    Room* ROOM = (Room*)calloc(1,sizeof(Room));
    ROOM->type = Library;
    ROOM->IsVisible = true;
    ROOM->RoomWidth = COMMON_ROOM_WIDTH;
    ROOM->RoomHeight = COMMON_ROOM_HEIGHT;
    ROOM->D = NULL;
    ROOM->U = NULL;
    ROOM->L = NULL;
    ROOM->R = NULL;
    ROOM->Squares = calloc(ROOM->RoomHeight, sizeof(*ROOM->Squares));
    if (type == 1)
    {
        CreateSquares(ROOM,Library1Squares);
        CreateEntities(ROOM,Library1Entities);
    }else if (type == 2)
    {
        CreateSquares(ROOM,Library2Squares);
        CreateEntities(ROOM,Library2Entities);
    }else if (type == 3)
    {
        CreateSquares(ROOM,Library3Squares);
        CreateEntities(ROOM,Library3Entities);
    }else if (type == 4)
    {
        CreateSquares(ROOM,Library4Squares);
        CreateEntities(ROOM,Library4Entities);
    }
    AppendRoom(MAP,ROOM);
    return ROOM;
}

Room* CreateEndRoom(int type,Map* MAP)
{
    Room* ROOM = (Room*)calloc(1,sizeof(Room));
    ROOM->type = EndRoom;
    ROOM->IsVisible = true;
    ROOM->RoomWidth = COMMON_ROOM_WIDTH;
    ROOM->RoomHeight = COMMON_ROOM_HEIGHT;
    ROOM->Squares = calloc(ROOM->RoomHeight, sizeof(*ROOM->Squares));
    CreateSquares(ROOM,EndRoomSquares);
    CreateEntities(ROOM,EndRoomEntities);
    AppendRoom(MAP,ROOM);
    return ROOM;
}


void UpdateMap()
{
    if (IsUpdateMap)
    {
        map = NextMap;
        room = map->head;
        if (room != NULL)
        {
            room->IsVisited = true;
        }
        Boss = NULL;
        player->x = room->RoomWidth/2*SQUARE_SIZE;
        player->y = room->RoomHeight/2*SQUARE_SIZE;
        IsUpdateMap = false;
        AudioPlaySfx(SFX_DOOR);
        LoadDelay();
    }
}