

#ifndef MAP_H
#define MAP_H

#include "common.h"

#define SQUARE_SIZE 50
#define COMMON_ROOM_WIDTH 15
#define COMMON_ROOM_HEIGHT 10
#define ROOM_RENDER_X (WINDOW_WIDTH- COMMON_ROOM_WIDTH * SQUARE_SIZE) / 2
#define ROOM_RENDER_Y (WINDOW_HEIGHT - COMMON_ROOM_HEIGHT * SQUARE_SIZE) *3 / 4


Room* CreateBeginningRoom();

Room* RoomInit(Room*);

Room* CreateInitialRoom(Room*);

void LoadSquares(Room*,SDL_Renderer*);

void LoadEntities(Room*,SDL_Renderer*);

void FreeRoom(Room*);

#endif //MAP_H
