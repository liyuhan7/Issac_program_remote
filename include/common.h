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
#define FPS 120
#define FRAME_DELAY (int)1000/FPS
#define ACC_SPEED_START 5
#define ACC_SPEED_STOP 1
#define PLAYER_BUFFET_SPEED 10;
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
#include "draw.h"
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

int Distance(int,int,int,int);

void InitScreen();

void CloseScreen();

int IsStart();

void CreateMap1();

#endif //COMMON_H
