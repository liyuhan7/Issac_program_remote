//
// Created by 24125 on 25-1-11.
//
#include "common.h"

void DrawInterfaceMayi(SDL_Renderer* renderer)
{
    SDL_Surface *SurfaceMayi =  IMG_Load("./external/image/Mayi.png");
    SDL_Texture *TextureMayi = SDL_CreateTextureFromSurface(renderer, SurfaceMayi);
    SDL_Rect RectMayi = {.x=420, .y=300, .w=120, .h=120};
    SDL_RenderCopy(renderer, TextureMayi, NULL, &RectMayi);
    SDL_RenderPresent(renderer);
    SDL_DestroyTexture(TextureMayi);
    SDL_FreeSurface(SurfaceMayi);
}
void DrawTittle(SDL_Window *window,SDL_Renderer* renderer)
{
    TTF_Init();
    TTF_Font *font = TTF_OpenFont("./external/font/ALGER.TTF", 200);
    SDL_Color FontColor = {.r=255, .g=255, .b=255, .a=255};
    SDL_Rect TittleRect = {.x=WINDOW_WIDTH*6/25, .y=WINDOW_HEIGHT/10, .w=500, .h=200};
    SDL_Surface* TittleSurface = TTF_RenderText_Solid(font, "M  a  y  i", FontColor);
    SDL_Texture* TittleTexture = SDL_CreateTextureFromSurface(renderer, TittleSurface);
    SDL_RenderCopy(renderer, TittleTexture, NULL, &TittleRect);
    SDL_RenderPresent(renderer);
    SDL_DestroyTexture(TittleTexture);
    SDL_FreeSurface(TittleSurface);
    TTF_CloseFont(font);
}
void DrawHintText(SDL_Window *window,SDL_Renderer* renderer)
{
    TTF_Init();
    TTF_Font *font = TTF_OpenFont("./external/font/ALGER.TTF", 150);
    SDL_Color FontColor = {.r=255, .g=255, .b=255, .a=255};
    SDL_Rect HintTextRect = {.x=WINDOW_WIDTH*9/50, .y=WINDOW_HEIGHT*3/4, .w=600, .h=80};
    SDL_Surface *HintTextSurface = TTF_RenderText_Solid(font, "Press  SPACE  to  start", FontColor);
    SDL_Texture* HintTextTexture = SDL_CreateTextureFromSurface(renderer, HintTextSurface);
    SDL_RenderCopy(renderer, HintTextTexture, NULL, &HintTextRect);
    SDL_RenderPresent(renderer);
    SDL_DestroyTexture(HintTextTexture);
    SDL_FreeSurface(HintTextSurface);
    TTF_CloseFont(font);
}

void DrawSquare(Square* square,SDL_Renderer* renderer)
{
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, square->surface);
    SDL_Rect RectSquare = {.x=ROOM_LOCATION_X+square->x*60, .y=ROOM_LOCATION_Y+square->y*60, .w=60, .h=60};
    SDL_RenderCopy(renderer, texture, NULL, &RectSquare);
    SDL_RenderPresent(renderer);
}

void DrawEntities(EntityList* entities,SDL_Renderer* renderer)
{
    Entity* entity = entities->head;
    while(entity != NULL)
    {
        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, entity->surface);
        SDL_Rect RectSquare = {.x=ROOM_LOCATION_X+entity->x*60, .y=ROOM_LOCATION_Y+entity->y*60, .w=60, .h=60};
        SDL_RenderCopy(renderer, texture, NULL, &RectSquare);
        SDL_RenderPresent(renderer);
        entity = entity->next;
    }
}