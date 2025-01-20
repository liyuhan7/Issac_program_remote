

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

#endif //MAP_H
