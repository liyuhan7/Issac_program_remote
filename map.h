#pragma once

#ifndef MAP_H
#define MAP_H

#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 60
#define INTERFACE_WIDTH 960
#define INTERFACE_HEIGHT 640
#define INTERFACE_LOCATION_X 240
#define INTERFACE_LOCATION_Y 120
typedef struct map
{
    int data[MAP_WIDTH][MAP_HEIGHT];
}Map;

int Interface_Init();

#endif //MAP_H
