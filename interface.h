//
// Created by 24125 on 25-1-11.
//

#ifndef INTERFACE_H
#define INTERFACE_H

#define INTERFACE_WIDTH 960
#define INTERFACE_HEIGHT 640
#define INTERFACE_LOCATION_X 240
#define INTERFACE_LOCATION_Y 120


int Interface_Init(SDL_Window*,SDL_Renderer*);

void BackgroundInit();

void DrawMayi();

void DrawTittle();

void DrawHintText();

#endif //INTERFACE_H
