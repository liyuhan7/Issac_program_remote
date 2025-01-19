//
// Created by 24125 on 25-1-19.
//
#include "common.h"

#include <math.h>

unsigned long long ID_LIBRARY;
int InvincibleTime;
SDL_Event op;
bool IsRunning = true;
Room* room;

int Distance(int x1, int y1, int x2, int y2)
{
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}