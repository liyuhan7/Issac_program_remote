
#include <math.h>

#include "common.h"

extern int InvincibleTime;
extern bool IsRunning;
extern Room* room;
extern Map* map;
extern Map* map1;
extern Map* map2;
extern Map* map3;
extern Map* map4;
extern Room* NextRoom;
extern Map* NextMap;
extern Player* player;
extern bool IsUpdateRoom;
extern bool IsUpdateMap;
extern int CardDamage;
extern int CardMoveSpeed;
extern int EndType;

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
        CreateSquares(ROOM,&InitialRoom1Squares);
        CreateEntities(ROOM,&InitialRoom1Entities);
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
    FreeEntity(&(ROOM->entities));
    for (int i = 0 ; i < ROOM->RoomHeight ; i++)
    {
        free(ROOM->Squares[i]);
    }
    free(ROOM->Squares);
    free(ROOM);
}

void CreateMap1()
{
    map1 = calloc(1,sizeof(Map));
    Room *InitialRoom = CreateInitialRoom(1,map1);
    Room *CommonRoom1 = CreateCommonRoom(1,map1);
    Room *CommonRoom2 = CreateCommonRoom(2,map1);
    Room *CommonRoom3 = CreateCommonRoom(3,map1);
    Room *CommonRoom4 = CreateCommonRoom(4,map1);
    Room *CommonRoom5 = CreateCommonRoom(5,map1);
    Room *CommonRoom6 = CreateCommonRoom(6,map1);
    Room *BonusRoom1 = CreateBonusRoom(1,map1);
    Room *BonusRoom2 = CreateBonusRoom(1,map1);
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

void CreateMap2()
{
    map2 = calloc(1,sizeof(Map));
    Room *InitialRoom = CreateInitialRoom(1,map2);
    Room *CommonRoom1 = CreateCommonRoom(1,map2);
    Room *CommonRoom2 = CreateCommonRoom(2,map2);
    Room *CommonRoom3 = CreateCommonRoom(3,map2);
    Room *CommonRoom4 = CreateCommonRoom(4,map2);
    Room *CommonRoom5 = CreateCommonRoom(5,map2);
    Room *CommonRoom6 = CreateCommonRoom(6,map2);
    Room *BonusRoom1 = CreateBonusRoom(1,map2);
    Room *BonusRoom2 = CreateBonusRoom(1,map2);
    Room *StoreRoom = CreateStoreRoom(1,map2);
    Room *CurseRoom = CreateCurseRoom(1,map2);
    Room *BossRoom = CreateBossRoom(1,map2);
    Room *HideRoom = CreateHideRoom(1,map2);
    Room *Library = CreateLibrary(1,map2);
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

void CreateMap3()
{
    map3 = calloc(1,sizeof(Map));
    Room *InitialRoom = CreateInitialRoom(1,map3);
    Room *CommonRoom1 = CreateCommonRoom(1,map3);
    Room *CommonRoom2 = CreateCommonRoom(2,map3);
    Room *CommonRoom3 = CreateCommonRoom(3,map3);
    Room *CommonRoom4 = CreateCommonRoom(4,map3);
    Room *CommonRoom5 = CreateCommonRoom(5,map3);
    Room *CommonRoom6 = CreateCommonRoom(6,map3);
    Room *BonusRoom1 = CreateBonusRoom(1,map3);
    Room *BonusRoom2 = CreateBonusRoom(1,map3);
    Room *StoreRoom = CreateStoreRoom(1,map3);
    Room *CurseRoom = CreateCurseRoom(1,map3);
    Room *BossRoom = CreateBossRoom(1,map3);
    Room *HideRoom = CreateHideRoom(1,map3);
    Room *Library = CreateLibrary(1,map3);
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
        CreateSquares(ROOM,&CommonRoom1Squares);
        CreateEntities(ROOM,&CommonRoom1Entities);
        break;
    case 2:
        CreateSquares(ROOM,&CommonRoom2Squares);
        CreateEntities(ROOM,&CommonRoom2Entities);
        break;
    case 3:
        CreateSquares(ROOM,&CommonRoom3Squares);
        CreateEntities(ROOM,&CommonRoom3Entities);
        break;
    case 4:
        CreateSquares(ROOM,&CommonRoom4Squares);
        CreateEntities(ROOM,&CommonRoom4Entities);
        break;
    case 5:
        CreateSquares(ROOM,&CommonRoom5Squares);
        CreateEntities(ROOM,&CommonRoom5Entities);
        break;
    case 6:
        CreateSquares(ROOM,&CommonRoom6Squares);
        CreateEntities(ROOM,&CommonRoom6Entities);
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
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/wall1.png");
                }else if (Room[i][j][1] == BonusRoomWall)
                {
                    ROOM->Squares[i][j].DetailType = BonusRoomWall;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/BonusRoomWall.png");
                }else if (Room[i][j][1] == CurseRoomWall)
                {
                    ROOM->Squares[i][j].DetailType = CurseRoomWall;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/CurseRoomWall.png");
                }else if (Room[i][j][1] == StoreRoomWall)
                {
                    ROOM->Squares[i][j].DetailType = StoreRoomWall;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/StoreRoomWall.png");
                }else if (Room[i][j][1] == HideRoomWall)
                {
                    ROOM->Squares[i][j].DetailType = HideRoomWall;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/HideRoomWall.png");
                }
            }else if (Room[i][j][0] == Floor)
            {
                ROOM->Squares[i][j].type = Floor;
                ROOM->Squares[i][j].IsReach = true;
                if (Room[i][j][1] == CommonFloor)
                {
                    ROOM->Squares[i][j].DetailType = CommonFloor;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/CommonFloor.png");
                }else if (Room[i][j][1] == CurseRoomFloor)
                {
                    ROOM->Squares[i][j].DetailType = CurseRoomFloor;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/CurseRoomFloor.png");
                }else if (Room[i][j][1] == StoreRoomFloor)
                {
                    ROOM->Squares[i][j].DetailType = StoreRoomFloor;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/StoreRoomFloor.png");
                }else if (Room[i][j][1] == HideRoomFloor)
                {
                    ROOM->Squares[i][j].DetailType = HideRoomFloor;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/HideRoomFloor.png");
                }else if (Room[i][j][1] == BossRoomFloor)
                {
                    ROOM->Squares[i][j].DetailType = BossRoomFloor;
                    if (!(rand()%3))
                    {
                        ROOM->Squares[i][j].surface = IMG_Load("./external/image/BossRoomFloor.png");
                    }else
                    {
                        ROOM->Squares[i][j].surface = IMG_Load("./external/image/CommonFloor1.png");
                    }
                }
            }else if (Room[i][j][0] == Door)
            {
                ROOM->Squares[i][j].type = Door;
                if (Room[i][j][1] == CommonDoor)
                {
                    ROOM->Squares[i][j].DetailType = CommonDoor;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/CommonDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == KeyDoor)
                {
                    ROOM->Squares[i][j].DetailType = KeyDoor;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/KeyDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == GoldenDoor)
                {
                    ROOM->Squares[i][j].DetailType = GoldenDoor;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/GoldenDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == StoreDoor)
                {
                    ROOM->Squares[i][j].DetailType = StoreDoor;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/StoreDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == CurseDoor)
                {
                    ROOM->Squares[i][j].DetailType = CurseDoor;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/CurseDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if(Room[i][j][1] == BossDoor)
                {
                    ROOM->Squares[i][j].DetailType = BossDoor;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/BossDoorClose.png");
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == HideDoor)
                {
                    ROOM->Squares[i][j].DetailType = HideDoor;
                    switch (ROOM->type)
                    {
                    case HideRoom:
                        ROOM->Squares[i][j].surface = IMG_Load("./external/image/HideRoomWall.png");
                        break;
                    case CommonRoom:
                        ROOM->Squares[i][j].surface = IMG_Load("./external/image/Wall1.png");
                        break;
                    case BonusRoom:
                        ROOM->Squares[i][j].surface = IMG_Load("./external/image/BonusRoomWall.png");
                        break;
                    case CurseRoom:
                        ROOM->Squares[i][j].surface = IMG_Load("./external/image/CurseRoomWall.png");
                        break;
                    case StoreRoom:
                        ROOM->Squares[i][j].surface = IMG_Load("./external/image/StoreRoomWall.png");
                        break;
                    default:
                        break;
                    }
                    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
                }else if (Room[i][j][1] == Portal)
                {
                    ROOM->Squares[i][j].DetailType = Portal;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/BossRoomFloor.png");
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
        CreateSquares(ROOM,&BonusRoom1Squares);
        CreateEntities(ROOM,&BonusRoom1Entities);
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
        CreateSquares(ROOM,&StoreRoom1Squares);
        CreateEntities(ROOM,&StoreRoom1Entities);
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
        CreateSquares(ROOM,&CurseRoom1Squares);
        CreateEntities(ROOM,&CurseRoom1Entities);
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
    CreateBoss(2,ROOM);
    if (type == 1)
    {
        CreateSquares(ROOM,&BossRoom1Squares);
        CreateEntities(ROOM,&BossRoom1Entities);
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
        CreateSquares(ROOM,&HideRoom1Squares);
        CreateEntities(ROOM,&HideRoom1Entities);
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
        CreateSquares(ROOM,&Library1Squares);
        CreateEntities(ROOM,&Library1Entities);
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
    CreateSquares(ROOM,&EndRoomSquares);
    CreateEntities(ROOM,&EndRoomEntities);
    AppendRoom(MAP,ROOM);
    return ROOM;
}


void UpdateMap()
{
    if (IsUpdateMap)
    {
        map = NextMap;
        room = map->head;
        player->x = room->RoomWidth/2*SQUARE_SIZE;
        player->y = room->RoomHeight/2*SQUARE_SIZE;
        IsUpdateMap = false;
        LoadDelay();
    }
}