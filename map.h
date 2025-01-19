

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

void DoEntity(Room*);

void MoveEntity(Room*,Entity*);

bool JudgeCrash(Entity*, Entity*);

void DetectPlayer(Room*);

void DetectEntity(Room*);

void MovePlayer(Room*,Entity*);

void MoveBuffet(Room*,Entity*);

void IsLimitValue(int*,const int);

#endif //MAP_H
