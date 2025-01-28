
#include <math.h>

#include "common.h"

extern int InvincibleTime;
extern bool IsRunning;
extern Room* room;
extern Map* map;
extern Room* NextRoom;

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
}

Room* CreateInitialRoom1()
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
    CreateSquares(ROOM,&InitialRoom1Squares);
    CreateEntities(ROOM,&InitialRoom1Entities);
    ROOM->IsExistMonster = false;
    AppendRoom(map,ROOM);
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
    Map* map1 = calloc(1,sizeof(Map));
    map = map1;
    Room *InitialRoom = CreateInitialRoom1();
    Room *CommonRoom1 = CreateCommonRoom1();
    Room *BonusRoom1 = CreateBonusRoom1();
    Room *StoreRoom = CreateStoreRoom();
    Room *CurseRoom = CreateCurseRoom1();
    Room *BossRoom = CreateBossRoom1();
    InitialRoom->U = CommonRoom1;
    CommonRoom1->D = InitialRoom;
    InitialRoom->R = BonusRoom1;
    BonusRoom1->L = InitialRoom;
    InitialRoom->D = StoreRoom;
    StoreRoom->U = InitialRoom;
    InitialRoom->L = CurseRoom;
    CurseRoom->R = InitialRoom;
    CommonRoom1->L = BossRoom;
    BossRoom->R = CommonRoom1;
    room = InitialRoom;
}

bool IsEmptyMap(Map* map)
{
    return map->head == NULL;
}

void AppendRoom(Map* map,Room* ROOM)
{
    if(IsEmptyMap(map))
    {
        map->head = ROOM;
        map->tail = ROOM;
        ROOM->next = NULL;
    }else
    {
        map->tail->next = ROOM;
        map->tail = ROOM;
        ROOM->next = NULL;
    }
}

void FreeMap(Map* map)
{
    Room *ROOM = map->head;
    while (ROOM != NULL)
    {
        Room *temp = ROOM;
        ROOM = ROOM->next;
        FreeRoom(temp);
    }
    free(map);
}

Room* CreateCommonRoom1()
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
    CreateSquares(ROOM,&CommonRoom1Squares);
    CreateEntities(ROOM,&CommonRoom1Entities);
    ROOM->IsExistMonster = true;
    AppendRoom(map,ROOM);
    return ROOM;
}

void UpdateRoom()
{
    room = NextRoom;
    NextRoom = NULL;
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
                if (Room[i][j][1] == Wall1)
                {
                    ROOM->Squares[i][j].DetailType = Wall1;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/wall1.png");
                }
            }else if (Room[i][j][0] == Floor)
            {
                ROOM->Squares[i][j].type = Floor;
                ROOM->Squares[i][j].IsReach = true;
                if (Room[i][j][1] == Floor1)
                {
                    ROOM->Squares[i][j].DetailType = Floor1;
                    ROOM->Squares[i][j].surface = IMG_Load("./external/image/floor2.png");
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
                }
            }
            ROOM->Squares[i][j].x = j;
            ROOM->Squares[i][j].y = i;
        }
    }
}

Room* CreateBonusRoom1()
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
    CreateSquares(ROOM,&BonusRoom1Squares);
    CreateEntities(ROOM,&BonusRoom1Entities);
    AppendRoom(map,ROOM);
    return ROOM;
}

Room* CreateStoreRoom()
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
    CreateSquares(ROOM,&StoreRoomSquares);
    CreateEntities(ROOM,&StoreRoomEntities);
    AppendRoom(map,ROOM);
    return ROOM;
}

Room* CreateCurseRoom1()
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
    CreateSquares(ROOM,&CurseRoomSquares);
    CreateEntities(ROOM,&CurseRoomEntities);
    AppendRoom(map,ROOM);
    return ROOM;
}

Room* CreateBossRoom1()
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
    CreateSquares(ROOM,&BossRoom1Squares);
    CreateEntities(ROOM,&BossRoom1Entities);
    CreateBoss(0,ROOM);
    ROOM->bonus = true;
    AppendRoom(map,ROOM);
    return ROOM;
}