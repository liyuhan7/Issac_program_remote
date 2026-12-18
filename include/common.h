//
// Created by 24125 on 25-1-11.
//
#pragma once

#ifndef COMMON_H
#define COMMON_H

#define WINDOW_WIDTH 960
#define WINDOW_HEIGHT 640
#define WINDOW_LOCATION_X 240
#define WINDOW_LOCATION_Y 120
#define FPS 60
#define FRAME_DELAY (1000 / FPS)
#define ACC_SPEED_START 2
#define ACC_SPEED_STOP 2
#define PLAYER_BUFFET_SPEED 10
#define MONSTER_BUFFET_SPEED 5

#define MIN(a,b) (((a)<(b))?(a):(b))
#define MAX(a,b) (((a)>(b))?(a):(b))
#define ABS(a) (((a)<0)?(-(a)):(a))

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include "assets.h"
#include "audio.h"
#include "draw.h"
#include "hud.h"
#include "interface.h"
#include "map.h"
#include "structs.h"
#include "player.h"
#include "entity.h"
#include "move.h"
#include "detect.h"
#include "prop.h"
#include "monster.h"
#include "boss.h"

extern unsigned long long ID_LIBRARY;
extern int InvincibleTime;
extern SDL_Event op;
extern bool IsRunning;
extern Room* room;
extern SDL_Window* window;
extern SDL_Renderer* renderer;
extern Player* player;
extern Map* map;
extern Map* map1;
extern Map* map2;
extern Map* map3;
extern Map* map4;
extern bool IsUpdateRoom;
extern bool IsUpdateMap;
extern Room* NextRoom;
extern Map* NextMap;
extern int EndType;
extern int PlayerType;
extern int SelectDelay;
extern int CardDamage;
extern int CardMoveSpeed;
extern Entity* Boss;
extern int effectDelay;
extern char effectText[100];
extern unsigned int RunSeed;
extern bool HasCustomSeed;
extern Uint32 RunStartTicks;
extern bool IsPausedRequested;

int Distance(int x1, int y1, int x2, int y2);

void InitScreen(void);

void CloseScreen(void);

int IsStart(void);

void CreateMap1(void);

#endif //COMMON_H
