

#ifndef MAP_H
#define MAP_H

#include "common.h"
#include "structs.h"

#define ROOM_SQUARE_SIZE 60
#define COMMON_ROOM_WIDTH 15
#define COMMON_ROOM_HEIGHT 10
#define ROOM_RENDER_X (WINDOW_WIDTH  - COMMON_ROOM_WIDTH * ROOM_SQUARE_SIZE) / 2
#define ROOM_RENDER_Y (WINDOW_HEIGHT - COMMON_ROOM_HEIGHT * ROOM_SQUARE_SIZE) / 2


Room* CreateBeginningRoom();

Room* RoomInit(Room*);

Room* CreateInitialRoom(Room*);

void LoadSquares(Room*,SDL_Renderer*);

void LoadEntities(Room*,SDL_Renderer*);


#endif //MAP_H
