
#include "common.h"

Room* CreateBeginningRoom()
{
    Room *room = (Room*)calloc(1,sizeof(Room));
    room->type = InitialRoom;
    return RoomInit(room);
}

Room* RoomInit(Room* room)
{
    if(room == NULL) return NULL;
    if (room->type == InitialRoom)
    {
        return CreateInitialRoom(room);
    }

}

void LoadSquares(Room* room,SDL_Renderer* renderer)
{
    for (int i = 0 ; i < room->RoomHeight ; i++)
    {
        for (int j = 0 ; j < room->RoomWidth ; j++)
        {
            DrawSquare(&(room->Squares[i][j]),renderer);
        }
    }
}

void LoadEntities(Room* room,SDL_Renderer* renderer)
{
    if (room == NULL) return;
    if (room->type == InitialRoom)
    {

    }
    DrawEntities(&(room->entities),renderer);
}


Room* CreateInitialRoom(Room* room)
{
    room->IsVisible = true;
    room->RoomWidth = COMMON_ROOM_WIDTH;
    room->RoomHeight = COMMON_ROOM_HEIGHT;
    room->D = NULL;
    room->U = NULL;
    room->L = NULL;
    room->R = NULL;
    room->Squares = calloc(room->RoomHeight, sizeof(*room->Squares));
    for (int i = 0 ; i < room->RoomHeight ; i++)
    {
        room->Squares[i] = calloc(room->RoomWidth,sizeof(Square));
        for (int j = 0 ; j < room->RoomWidth ; j++)
        {
            if (i == 0 || i == room->RoomHeight-1|| j == 0 || j == room->RoomWidth-1)
            {
                room->Squares[i][j].type = wall;
                room->Squares[i][j].surface = IMG_Load("./external/image/wall1.png");
                room->Squares[i][j].IsReach = false;
            }else
            {
                room->Squares[i][j].type = floor;
                room->Squares[i][j].surface = IMG_Load("./external/image/floor2.png");
                room->Squares[i][j].IsReach = true;
            }
            room->Squares[i][j].x = j;
            room->Squares[i][j].y = i;
        }
    }
    AppendEntity(&(room->entities),InitPlayer());
    return room;
}
void FreeRoom(Room* room)
{
    FreeEntity(&(room->entities));
    for (int i = 0 ; i < room->RoomHeight ; i++)
    {
        free(room->Squares[i]);
    }
    free(room->Squares);
    free(room);
}
