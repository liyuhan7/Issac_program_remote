

#ifndef MAP_H
#define MAP_H

#include "common.h"

#define SQUARE_SIZE 50
#define COMMON_ROOM_WIDTH 15
#define COMMON_ROOM_HEIGHT 11
#define ROOM_RENDER_X (WINDOW_WIDTH- COMMON_ROOM_WIDTH * SQUARE_SIZE) / 2
#define ROOM_RENDER_Y (WINDOW_HEIGHT - COMMON_ROOM_HEIGHT * SQUARE_SIZE) *3 / 4



Room* CreateInitialRoom();

void LoadSquares();

void LoadEntities();

void LoadPlayer();

void FreeRoom(Room*);

void FreeMap(Map*);

void DoEntity();

void CreateMap1();

bool IsEmptyMap(Map*);

void AppendRoom(Map*,Room*);

Room* CreateCommonRoom1();

void UpdateRoom();

void CreateSquares(Room*,SquareType (*)[COMMON_ROOM_WIDTH]);

static SquareType CommonRoom1Squares[][COMMON_ROOM_WIDTH]={
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,3,1,1,1,1,1,1,1}
};

static EntityType CommonRoom1Entities[][COMMON_ROOM_WIDTH] =
{
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},
    {-1,-1,-1,2,-1,-1,-1,-1,-1,-1,-1,2,-1,-1,-1},
    {-1,-1,-1,2,-1,-1,-1,0,-1,-1,-1,2,-1,-1,-1},
    {-1,2,2,2,-1,-1,-1,-1,-1,-1,-1,2,2,2,-1},
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1,-1,-1},
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},
    {-1,-1,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},
    {-1,2,2,2,-1,-1,-1,-1,-1,-1,-1,2,2,2,-1},
    {-1,-1,-1,2,-1,-1,-1,-1,-1,-1,-1,2,-1,-1,-1},
    {-1,-1,-1,2,-1,-1,-1,-1,-1,-1,-1,2,-1,-1,-1},
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}
};

#endif //MAP_H
