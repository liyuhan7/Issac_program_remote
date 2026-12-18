#ifndef HUD_H
#define HUD_H

#include "common.h"

void ComputeMapGridCoordinates(Map* target_map);
void DrawGameHud(void);
void DrawPauseOverlay(void);
void DrawVictoryInterface(void);
int RunPauseMenu(void);

#endif // HUD_H
