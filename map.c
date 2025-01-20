
#include "common.h"

extern int InvincibleTime;
extern bool IsRunning;
extern Room* room;

Room* CreateBeginningRoom()
{
    Room *ROOM = (Room*)calloc(1,sizeof(Room));
    ROOM->type = InitialRoom;
    return RoomInit(ROOM);
}

Room* RoomInit(Room* ROOM)
{
    if(ROOM == NULL) return NULL;
    if (ROOM->type == InitialRoom)
    {
        return CreateInitialRoom(ROOM);
    }

}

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
    if (room == NULL) return;
    if (room->type == InitialRoom)
    {

    }
    DrawEntities(&(room->entities));
}

void LoadPlayer()
{
    DrawPlayerIcon();
    DrawPlayer();
}


Room* CreateInitialRoom(Room* ROOM)
{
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
                ROOM->Squares[i][j].IsReach = false;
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
    CreatePlayer(ROOM);
    CreateMonster(ROOM);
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

void FreeRoom()
{
    FreeEntity(&(room->entities));
    for (int i = 0 ; i < room->RoomHeight ; i++)
    {
        free(room->Squares[i]);
    }
    free(room->Squares);
    free(room);
}
