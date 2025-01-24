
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
    DrawEntities(&(room->entities));
}

void LoadPlayer()
{
    DrawPlayerIcon();
    DrawPlayer();
}


Room* CreateInitialRoom()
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
    for (int i = 0 ; i < ROOM->RoomHeight ; i++)
    {
        ROOM->Squares[i] = calloc(ROOM->RoomWidth,sizeof(Square));
        for (int j = 0 ; j < ROOM->RoomWidth ; j++)
        {
            if (i == 0 || i == ROOM->RoomHeight-1|| j == 0 || j == ROOM->RoomWidth-1)
            {
                ROOM->Squares[i][j].type = wall;
                ROOM->Squares[i][j].surface = IMG_Load("./external/image/wall1.png");
            }else
            {
                ROOM->Squares[i][j].type = Floor;
                ROOM->Squares[i][j].surface = IMG_Load("./external/image/floor2.png");
                ROOM->Squares[i][j].IsReach = true;
            }
            ROOM->Squares[i][j].x = j;
            ROOM->Squares[i][j].y = i;
        }
    }
    ROOM->Squares[0][COMMON_ROOM_WIDTH/2].type = KeyDoor;
    ROOM->Squares[0][COMMON_ROOM_WIDTH/2].surface = IMG_Load("./external/image/KeyDoorClose.png");
    ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[0][COMMON_ROOM_WIDTH/2];
    ROOM->IsExistMonster = false;
    return ROOM;
}

void DoEntity()
{
    Entity* target = room->entities.head;
    while (target != NULL)
    {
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
    Room *InitialRoom = CreateInitialRoom();
    AppendRoom(map1, InitialRoom);
    Room *CommonRoom1 = CreateCommonRoom1();
    AppendRoom(map1, CommonRoom1);
    InitialRoom->U = CommonRoom1;
    CommonRoom1->D = InitialRoom;
    room = InitialRoom;
    map = map1;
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
    ROOM->Squares = calloc(ROOM->RoomHeight, sizeof(*ROOM->Squares));
    CreateSquares(ROOM,&CommonRoom1Squares);
    for (int i = 0 ; i < ROOM->RoomHeight ; i++)
    {
        for (int j = 0 ; j < ROOM->RoomWidth ; j++)
        {
            CreateEntity(CommonRoom1Entities[i][j],ROOM,j,i);
        }
    }
    ROOM->IsExistMonster = true;
    return ROOM;
}

void UpdateRoom()
{
    room = NextRoom;
    NextRoom = NULL;
}

void CreateSquares(Room* ROOM,SquareType (*Room)[COMMON_ROOM_WIDTH])
{
    for (int i = 0;i < ROOM-> RoomHeight ;i++)
    {
        ROOM->Squares[i] = calloc(ROOM->RoomWidth, sizeof(*ROOM->Squares[i]));
        for (int j = 0 ; j < ROOM-> RoomWidth ; j++)
        {
            if (Room[i][j] == wall)
            {
                ROOM->Squares[i][j].type = wall;
                ROOM->Squares[i][j].surface = IMG_Load("./external/image/wall1.png");
                ROOM->Squares[i][j].IsReach = false;
            }else if (Room[i][j] == Floor)
            {
                ROOM->Squares[i][j].type = Floor;
                ROOM->Squares[i][j].surface = IMG_Load("./external/image/floor2.png");
                ROOM->Squares[i][j].IsReach = true;
            }else if (Room[i][j] == CommonDoor)
            {
                ROOM->Squares[i][j].type = CommonDoor;
                ROOM->Squares[i][j].surface = IMG_Load("./external/image/CommonDoorClose.png");
                ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
            }else if (Room[i][j] == KeyDoor)
            {
                ROOM->Squares[i][j].type = KeyDoor;
                ROOM->Squares[i][j].surface = IMG_Load("./external/image/KeyDoorClose.png");
                ROOM->door[ROOM->DoorNumber++] = &ROOM->Squares[i][j];
            }
            ROOM->Squares[i][j].x = j;
            ROOM->Squares[i][j].y = i;
        }
    }
}