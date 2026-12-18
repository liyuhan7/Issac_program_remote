#ifndef DRAW_H
#define DRAW_H

#include "common.h"
#include "structs.h"

void LoadDelay(void);
void DrawInterfaceMayi(void);
void DrawDeathInterface(void);
void DrawTittle(void);
void DrawHintText(void);
void DrawSquare(Square*);
void DrawEntities(EntityList*);
void DrawPlayerIcon(void);
void DrawPlayer(void);
void DrawInvincible(void);
void DrawEntity(Entity*);
void DrawPlayerProps(void);
void DrawPickUpPropEffect(void);
void DrawPlayerSelect(void);

#endif // DRAW_H
