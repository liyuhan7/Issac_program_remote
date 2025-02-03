//
// Created by 24125 on 25-1-11.
//
#include "common.h"

extern int InvincibleTime;
extern Room* room;
extern SDL_Renderer* renderer;
extern SDL_Window* window;
extern Player* player;
SDL_Texture* effectTextTexture;
SDL_Surface* effectTextSurface;
char effectText[100];
int effectDelay;
extern int PlayerType;


void LoadDelay()
{
    TTF_Init();
    TTF_Init();
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0xFF);
    SDL_RenderClear(renderer);
    TTF_Font *font = TTF_OpenFont("./external/font/ALGER.TTF", 200);
    SDL_Color FontColor = {.r=255, .g=255, .b=255, .a=255};
    SDL_Rect TittleRect = {.x=WINDOW_WIDTH*6/25, .y=WINDOW_HEIGHT/4, .w=500, .h=200};
    SDL_Surface* TittleSurface = TTF_RenderText_Solid(font, "L o a d i n g", FontColor);
    SDL_Texture* TittleTexture = SDL_CreateTextureFromSurface(renderer, TittleSurface);
    SDL_RenderCopy(renderer, TittleTexture, NULL, &TittleRect);
    SDL_RenderPresent(renderer);
    SDL_DestroyTexture(TittleTexture);
    SDL_FreeSurface(TittleSurface);
    TTF_CloseFont(font);
    SDL_RenderPresent(renderer);
    SDL_Delay(500);
    TTF_Quit();
}

void DrawInterfaceMayi()
{
    SDL_Surface *SurfaceMayi =  IMG_Load("./external/image/Mayi_left.png");
    SDL_Texture *TextureMayi = SDL_CreateTextureFromSurface(renderer, SurfaceMayi);
    SDL_Rect RectMayi = {.x=420, .y=300, .w=120, .h=120};
    SDL_RenderCopy(renderer, TextureMayi, NULL, &RectMayi);
    SDL_DestroyTexture(TextureMayi);
    SDL_FreeSurface(SurfaceMayi);
    SDL_RenderPresent(renderer);
}

void DrawDeathInterface()
{
    BackgroundInit();
    DrawTittle();
    TTF_Init();
    TTF_Font *font = TTF_OpenFont("./external/font/ALGER.TTF", 200);
    SDL_Color QuitFontColor = {.r=255, .g=0, .b=0, .a=255};
    SDL_Color ContinueFontColor = {.r=0, .g=255, .b=0, .a=255};
    //Quit;
    SDL_Rect QuitRect = {.x=WINDOW_WIDTH*7/25, .y=WINDOW_HEIGHT/10*7, .w=400, .h=50};
    SDL_Surface* QuitSurface = TTF_RenderText_Solid(font, "Quit : Esc", QuitFontColor);
    SDL_Texture* QuitTexture = SDL_CreateTextureFromSurface(renderer, QuitSurface);
    SDL_RenderCopy(renderer, QuitTexture, NULL, &QuitRect);
    SDL_DestroyTexture(QuitTexture);
    SDL_FreeSurface(QuitSurface);
    //Continue;
    SDL_Rect ContinueRect = {.x=WINDOW_WIDTH*6/25, .y=WINDOW_HEIGHT/10*5, .w=500, .h=50};
    SDL_Surface* ContinueSurface = TTF_RenderText_Solid(font, "Continue : Space", ContinueFontColor);
    SDL_Texture* ContinueTexture = SDL_CreateTextureFromSurface(renderer, ContinueSurface);
    SDL_RenderCopy(renderer, ContinueTexture, NULL, &ContinueRect);
    SDL_DestroyTexture(ContinueTexture);
    SDL_FreeSurface(ContinueSurface);
    SDL_RenderPresent(renderer);
    TTF_CloseFont(font);
    TTF_Quit();
}

void DrawTittle()
{
    TTF_Init();
    TTF_Font *font = TTF_OpenFont("./external/font/ALGER.TTF", 200);
    SDL_Color FontColor = {.r=255, .g=255, .b=255, .a=255};
    SDL_Rect TittleRect = {.x=WINDOW_WIDTH*6/25, .y=WINDOW_HEIGHT/10, .w=500, .h=200};
    SDL_Surface* TittleSurface = TTF_RenderText_Solid(font, "M  a  y  i", FontColor);
    SDL_Texture* TittleTexture = SDL_CreateTextureFromSurface(renderer, TittleSurface);
    SDL_RenderCopy(renderer, TittleTexture, NULL, &TittleRect);
    SDL_DestroyTexture(TittleTexture);
    SDL_FreeSurface(TittleSurface);
    SDL_RenderPresent(renderer);
    TTF_CloseFont(font);
    TTF_Quit();
}

void DrawHintText()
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

void DrawSquare(Square* square)
{
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, square->surface);
    SDL_Rect RectSquare = {.x=ROOM_RENDER_X+square->x*SQUARE_SIZE, .y=ROOM_RENDER_Y+square->y*SQUARE_SIZE, .w=SQUARE_SIZE, .h=SQUARE_SIZE};
    SDL_RenderCopy(renderer, texture, NULL, &RectSquare);
    SDL_DestroyTexture(texture);
    if (square->DetailType == HideDoor && square->IsOpen == true)
    {
        SDL_Surface* HideDoorSurface = IMG_Load("./external/image/HideDoor.png");
        SDL_Texture* HideDoorTexture = SDL_CreateTextureFromSurface(renderer, HideDoorSurface);
        SDL_RenderCopy(renderer, HideDoorTexture, NULL, &RectSquare);
        SDL_DestroyTexture(HideDoorTexture);
        SDL_FreeSurface(HideDoorSurface);
    }
}

void DrawEntity(Entity* entity)
{
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, entity->surface);
    SDL_Rect RectSquare = {.x=ROOM_RENDER_X+entity->x, .y=ROOM_RENDER_Y+entity->y, .w=entity->w, .h=entity->h};
    SDL_RenderCopy(renderer, texture, NULL, &RectSquare);
    SDL_DestroyTexture(texture);
    if (entity->HaveCondition)
    {
        SDL_Surface* PriceSurface = IMG_Load("./external/image/CoinEntity.png");
        SDL_Texture* PriceTexture = SDL_CreateTextureFromSurface(renderer, PriceSurface);
        SDL_Rect PriceRect = {.x=ROOM_RENDER_X+entity->x+SQUARE_SIZE/2, .y=ROOM_RENDER_Y+entity->y+SQUARE_SIZE, .w=SQUARE_SIZE/2, .h=SQUARE_SIZE/2};\
        SDL_RenderCopy(renderer, PriceTexture, NULL, &PriceRect);
        SDL_DestroyTexture(PriceTexture);
        SDL_FreeSurface(PriceSurface);
        TTF_Init();
        TTF_Font *font = TTF_OpenFont("./external/font/ALGER.TTF", 250);
        SDL_Color FontColor = {.r=255, .g=255, .b=255, .a=255};
        char Price[3]={0};
        sprintf(Price, "%d", entity->ConditionValue);
        SDL_Rect PriceNumberRect = {.x = ROOM_RENDER_X+entity->x, .y = ROOM_RENDER_Y+entity->y+SQUARE_SIZE, .w=SQUARE_SIZE/2, .h=SQUARE_SIZE/2};
        SDL_Surface *PriceNumberSurface = TTF_RenderText_Solid(font, Price, FontColor);
        SDL_Texture *PriceNumberTexture = SDL_CreateTextureFromSurface(renderer, PriceNumberSurface);
        SDL_RenderCopy(renderer, PriceNumberTexture, NULL, &PriceNumberRect);
        SDL_DestroyTexture(PriceNumberTexture);
        SDL_FreeSurface(PriceNumberSurface);
        TTF_CloseFont(font);
    }
    if (entity->type == boss)
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_Rect BossHpMax = {ROOM_RENDER_X+2*SQUARE_SIZE, ROOM_RENDER_Y+SQUARE_SIZE/5,  500, 30};
        SDL_RenderFillRect(renderer, &BossHpMax);
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_Rect BossHp = {ROOM_RENDER_X+2*SQUARE_SIZE, ROOM_RENDER_Y+SQUARE_SIZE/5, entity->hp*500 / entity->hp_max, 30};
        SDL_RenderFillRect(renderer, &BossHp);
    }
}

void DrawEntities(EntityList* entities)
{
    Entity* entity = entities->head;
    while(entity != NULL)
    {
        DrawEntity(entity);
        entity = entity->next;
    }
}

void DrawPlayerIcon()
{
    TTF_Init();
    TTF_Font *font = TTF_OpenFont("./external/font/ALGER.TTF", 250);
    SDL_Color FontColor = {.r=255, .g=255, .b=255, .a=255};
    for (int i = 0 ; i < player->hp_max ; i+=2)
    {
        SDL_Surface* Surface = NULL;
        if (i < player->hp)
        {
            if (player->hp - i >= 2)
            {
                Surface = IMG_Load("./external/image/full_hp.png");
            }else if (player->hp - i == 1)
            {
                Surface = IMG_Load("./external/image/half_hp.png");
            }
        }else
        {
            Surface = IMG_Load("./external/image/spare_hp.png");
        }
        SDL_Texture* Texture = SDL_CreateTextureFromSurface(renderer, Surface);
        SDL_Rect rect = {.x = ROOM_RENDER_X+i/2*30,.y = 20,.w = 30,.h = 30};
        SDL_RenderCopy(renderer, Texture, NULL, &rect);
        SDL_DestroyTexture(Texture);
        SDL_FreeSurface(Surface);
    }
    if (player->HaveSoulHeart)
    {
        for (int i = 0 ; i < player->SoulHeartValue ; i+=2)
        {
            SDL_Surface* Surface = NULL;
            if (player->SoulHeartValue - i >= 2)
            {
                Surface = IMG_Load("./external/image/full_sh.png");
            }else if (player->SoulHeartValue - i == 1)
            {
                Surface = IMG_Load("./external/image/half_sh.png");
            }
            SDL_Texture* Texture = SDL_CreateTextureFromSurface(renderer, Surface);
            SDL_Rect rect = {.x = ROOM_RENDER_X+(player->hp_max/2+i/2)*30,.y = 20,.w = 30,.h = 30};
            SDL_RenderCopy(renderer, Texture, NULL, &rect);
            SDL_DestroyTexture(Texture);
            SDL_FreeSurface(Surface);
        }
    }
    if (player->HaveSoulHeart)
    {
        for (int i = 0 ; i < player->SoulHeartValue ; i+=2)
        {
            SDL_Surface* Surface = NULL;
            if (player->SoulHeartValue - i >= 2)
            {
                Surface = IMG_Load("./external/image/full_sh.png");
            }else if (player->SoulHeartValue - i == 1)
            {
                Surface = IMG_Load("./external/image/half_sh.png");
            }
            SDL_Texture* Texture = SDL_CreateTextureFromSurface(renderer, Surface);
            SDL_Rect rect = {.x = ROOM_RENDER_X+(player->hp_max/2+i/2)*30,.y = 20,.w = 30,.h = 30};
            SDL_RenderCopy(renderer, Texture, NULL, &rect);
            SDL_DestroyTexture(Texture);
            SDL_FreeSurface(Surface);
        }
    }
    if (player->HaveBlackHeart)
    {
        for (int i = 0 ; i < player->BlackHeartValue ; i+=2)
        {
            SDL_Surface* Surface = NULL;
            if (player->BlackHeartValue - i >= 2)
            {
                Surface = IMG_Load("./external/image/full_bh.png");
            }else if (player->BlackHeartValue - i == 1)
            {
                Surface = IMG_Load("./external/image/half_bh.png");
            }
            SDL_Texture* Texture = SDL_CreateTextureFromSurface(renderer, Surface);
            SDL_Rect rect = {.x = ROOM_RENDER_X+(player->hp_max/2+player->SoulHeartValue/2+i/2)*30,.y = 20,.w = 30,.h = 30};
            SDL_RenderCopy(renderer, Texture, NULL, &rect);
            SDL_DestroyTexture(Texture);
            SDL_FreeSurface(Surface);
        }
    }
    //draw hp
    SDL_Surface* SurfaceMoney = IMG_Load("./external/image/CoinIcon.png");
    SDL_Texture* TextureMoney = SDL_CreateTextureFromSurface(renderer, SurfaceMoney);
    SDL_Rect RectMoney = {.x = 0,.y = ROOM_RENDER_Y+SQUARE_SIZE,.w = 30,.h = 30};
    SDL_RenderCopy(renderer, TextureMoney, NULL, &RectMoney);
    SDL_DestroyTexture(TextureMoney);
    SDL_FreeSurface(SurfaceMoney);
    char money[4]={0};
    sprintf(money, "%03d", player->Money);
    SDL_Rect MoneyNumberRect = {.x = 40, .y = ROOM_RENDER_Y+SQUARE_SIZE, .w=60, .h=30};
    SDL_Surface *MoneyNumberSurface = TTF_RenderText_Solid(font, money, FontColor);
    SDL_Texture *MoneyNumberTexture = SDL_CreateTextureFromSurface(renderer, MoneyNumberSurface);
    SDL_RenderCopy(renderer, MoneyNumberTexture, NULL, &MoneyNumberRect);
    SDL_DestroyTexture(MoneyNumberTexture);
    SDL_FreeSurface(MoneyNumberSurface);
    //draw money
    SDL_Surface* SurfaceBomb = IMG_Load("./external/image/BombIcon.png");
    SDL_Texture* TextureBomb = SDL_CreateTextureFromSurface(renderer, SurfaceBomb);
    SDL_Rect RectBomb = {.x = 0,.y = ROOM_RENDER_Y+SQUARE_SIZE+40,.w = 30,.h = 30};
    SDL_RenderCopy(renderer, TextureBomb, NULL, &RectBomb);
    SDL_DestroyTexture(TextureBomb);
    SDL_FreeSurface(SurfaceBomb);
    char bomb[4]={0};
    sprintf(bomb, "%03d", player->BombNumber);
    SDL_Rect BombNumberRect = {.x = 40, .y = ROOM_RENDER_Y+SQUARE_SIZE+40, .w=60, .h=30};
    SDL_Surface *BombNumberSurface = TTF_RenderText_Solid(font, bomb, FontColor);
    SDL_Texture *BombNumberTexture = SDL_CreateTextureFromSurface(renderer, BombNumberSurface);
    SDL_RenderCopy(renderer, BombNumberTexture, NULL, &BombNumberRect);
    SDL_DestroyTexture(BombNumberTexture);
    SDL_FreeSurface(BombNumberSurface);
    //draw boom
    SDL_Surface* SurfaceKey = IMG_Load("./external/image/KeyIcon.png");
    SDL_Texture* TextureKey = SDL_CreateTextureFromSurface(renderer, SurfaceKey);
    SDL_Rect RectKey = {.x = 0,.y = ROOM_RENDER_Y+SQUARE_SIZE+80,.w = 30,.h = 30};
    SDL_RenderCopy(renderer, TextureKey, NULL, &RectKey);
    SDL_DestroyTexture(TextureKey);
    SDL_FreeSurface(SurfaceKey);
    char key[4]={0};
    sprintf(key, "%03d", player->KeyNumber);
    SDL_Rect KeyNumberRect = {.x = 40, .y = ROOM_RENDER_Y+SQUARE_SIZE+80, .w=60, .h=30};
    SDL_Surface *KeyNumberSurface = TTF_RenderText_Solid(font, key, FontColor);
    SDL_Texture *KeyNumberTexture = SDL_CreateTextureFromSurface(renderer, KeyNumberSurface);
    SDL_RenderCopy(renderer, KeyNumberTexture, NULL, &KeyNumberRect);
    SDL_DestroyTexture(KeyNumberTexture);
    SDL_FreeSurface(KeyNumberSurface);
    //draw prop
    if (player->PlayerProp!=NULL)
    {
        SDL_Texture* TextureProp = SDL_CreateTextureFromSurface(renderer, player->PlayerProp->surface);
        SDL_Rect PropRect = {0,0,80,80};
        SDL_RenderCopy(renderer, TextureProp, NULL, &PropRect);
        SDL_DestroyTexture(TextureProp);
        if (player->PlayerProp->chargeValue == 0)return;
        SDL_Rect PropChargeRect = {80,0,10,80};
        SDL_SetRenderDrawColor(renderer, 128, 128, 128, 0);
        SDL_RenderFillRect(renderer, &PropChargeRect);
        int ChargeValueHeight = 80/player->PlayerProp->chargeValue;
        for (int i = 0 ; i < player->PlayerProp->chargeValue ; i++)
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            SDL_Rect ChargeValueRect = {80,i*ChargeValueHeight,10,1};
            SDL_RenderFillRect(renderer, &ChargeValueRect);
        }
        for (int i = 0 ; i < player->PlayerProp->chargeValue-player->PlayerProp->DelayTime ; i++)
        {
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, 0);
            SDL_Rect ChargeValueRect = {80,(player->PlayerProp->chargeValue-1-i) * ChargeValueHeight,10,ChargeValueHeight-1};
            SDL_RenderFillRect(renderer, &ChargeValueRect);
        }
    }
    //draw Trinket
    if (player->PlayerTrinket!=NULL)
    {
        SDL_Texture* TextureTrinket = SDL_CreateTextureFromSurface(renderer, player->PlayerTrinket->surface);
        SDL_Rect TrinketRect = {0,WINDOW_HEIGHT-80,80,80};
        SDL_RenderCopy(renderer, TextureTrinket, NULL, &TrinketRect);
        SDL_DestroyTexture(TextureTrinket);
    }
    //draw card
    if (player->PlayerCard!=NULL)
    {
        SDL_Texture* TextureCard = SDL_CreateTextureFromSurface(renderer, player->PlayerCard->surface);
        SDL_Rect CardRect = {WINDOW_WIDTH-80,WINDOW_HEIGHT-80,80,80};
        SDL_RenderCopy(renderer, TextureCard, NULL, &CardRect);
        SDL_DestroyTexture(TextureCard);
    }
    TTF_CloseFont(font);
}

void DrawInvincible()
{
    if (InvincibleTime % 10)
    {
        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, player->surface);
        SDL_Rect RectSquare = {.x=ROOM_RENDER_X+player->x, .y=ROOM_RENDER_Y+player->y, .w=player->w, .h=player->h};
        SDL_RenderCopy(renderer, texture, NULL, &RectSquare);
        SDL_DestroyTexture(texture);
        InvincibleTime--;
    }else
    {
        InvincibleTime--;
    }
}

void DrawPlayer()
{
    if (player->IsInvincible)DrawInvincible();
    else
    {
        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, player->surface);
        SDL_Rect RectSquare = {.x=ROOM_RENDER_X+player->x, .y=ROOM_RENDER_Y+player->y, .w=player->w, .h=player->h};
        SDL_RenderCopy(renderer, texture, NULL, &RectSquare);
        SDL_DestroyTexture(texture);
    }
}

void DrawPlayerProps()
{
    Entity* target = player->props.head;
    while (target != NULL)
    {
        if (target->DetailType == BrotherBobby || target->DetailType == HaloOfFiles)
        {
            SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, target->surface);
            SDL_Rect RectSquare = {.x=ROOM_RENDER_X+target->x, .y=ROOM_RENDER_Y+target->y, .w=target->w, .h=target->h};
            SDL_RenderCopy(renderer, texture, NULL, &RectSquare);
            SDL_DestroyTexture(texture);
        }
        target = target->next;
    }
}

void DrawPickUpPropEffect()
{
    if (effectDelay==0)return;
    TTF_Init();
    TTF_Font *font = TTF_OpenFont("./external/font/ALGER.TTF", 150);
    SDL_Color FontColor = {.r=255, .g=255, .b=255, .a=0};
    SDL_Rect effectRect = {.w=500, .h=50, .x=ROOM_RENDER_X+5*SQUARE_SIZE/2, .y=ROOM_RENDER_Y+2*SQUARE_SIZE};
    if (effectDelay == 50 || effectDelay == 500)
    {
        effectTextSurface = TTF_RenderText_Solid(font, effectText, FontColor);
        effectTextTexture = SDL_CreateTextureFromSurface(renderer, effectTextSurface);
    }
    SDL_RenderCopy(renderer, effectTextTexture, NULL, &effectRect);
    if (effectDelay > 0)effectDelay--;
    if (effectDelay == 0)
    {
        SDL_DestroyTexture(effectTextTexture);
        SDL_FreeSurface(effectTextSurface);
        effectTextSurface = NULL;
        effectTextTexture = NULL;
        memset(effectText,0,sizeof(effectText));
    }
    TTF_CloseFont(font);
    TTF_Quit();
}

void DrawPlayerSelect()
{
    BackgroundInit();
    TTF_Init();
    TTF_Font *font = TTF_OpenFont("./external/font/ALGER.TTF", 150);
    SDL_Color FontColor = {.r=255, .g=255, .b=255, .a=0};
    SDL_Surface *surfaceLeft = IMG_Load("./external/image/LEFT.png");
    SDL_Texture *textureLeft = SDL_CreateTextureFromSurface(renderer, surfaceLeft);
    SDL_Rect LeftRect = {.x = 320, .y = 540, .w = 100, .h = 100};
    SDL_RenderCopy(renderer, textureLeft, NULL, &LeftRect);
    SDL_DestroyTexture(textureLeft);
    SDL_FreeSurface(surfaceLeft);
    SDL_Surface *surfaceRight = IMG_Load("./external/image/RIGHT.png");
    SDL_Texture *textureRight = SDL_CreateTextureFromSurface(renderer, surfaceRight);
    SDL_Rect RightRect = {.x = 560, .y = 540, .w = 100, .h = 100};
    SDL_RenderCopy(renderer, textureRight, NULL, &RightRect);
    SDL_DestroyTexture(textureRight);
    SDL_FreeSurface(surfaceRight);
    if (PlayerType == 0)
    {
        SDL_Rect NameRect = {.x=WINDOW_WIDTH*6/25, .y=WINDOW_HEIGHT/10, .w=500, .h=200};
        SDL_Surface* NameSurface = TTF_RenderText_Solid(font, "M  a  y  i", FontColor);
        SDL_Texture* NameTexture = SDL_CreateTextureFromSurface(renderer, NameSurface);
        SDL_RenderCopy(renderer, NameTexture, NULL, &NameRect);
        SDL_DestroyTexture(NameTexture);
        SDL_FreeSurface(NameSurface);
        SDL_Surface *SurfaceMayi =  IMG_Load("./external/image/Mayi_left.png");
        SDL_Texture *TextureMayi = SDL_CreateTextureFromSurface(renderer, SurfaceMayi);
        SDL_Rect RectMayi = {.x=420, .y=300, .w=120, .h=120};
        SDL_RenderCopy(renderer, TextureMayi, NULL, &RectMayi);
        SDL_DestroyTexture(TextureMayi);
        SDL_FreeSurface(SurfaceMayi);
    }else if(PlayerType == 1)
    {
        SDL_Rect NameRect = {.x=WINDOW_WIDTH*6/25, .y=WINDOW_HEIGHT/10, .w=500, .h=200};
        SDL_Surface* NameSurface = TTF_RenderText_Solid(font, "N   i   u", FontColor);
        SDL_Texture* NameTexture = SDL_CreateTextureFromSurface(renderer, NameSurface);
        SDL_RenderCopy(renderer, NameTexture, NULL, &NameRect);
        SDL_DestroyTexture(NameTexture);
        SDL_FreeSurface(NameSurface);
        SDL_Surface *SurfaceNiu =  IMG_Load("./external/image/Niu_left.png");
        SDL_Texture *TextureNiu = SDL_CreateTextureFromSurface(renderer, SurfaceNiu);
        SDL_Rect RectNiu = {.x=420, .y=300, .w=120, .h=120};
        SDL_RenderCopy(renderer, TextureNiu, NULL, &RectNiu);
        SDL_DestroyTexture(TextureNiu);
        SDL_FreeSurface(SurfaceNiu);
    }else if(PlayerType == 2)
    {
        SDL_Rect NameRect = {.x=WINDOW_WIDTH*6/25, .y=WINDOW_HEIGHT/10, .w=500, .h=200};
        SDL_Surface* NameSurface = TTF_RenderText_Solid(font, "S h u i l o n g", FontColor);
        SDL_Texture* NameTexture = SDL_CreateTextureFromSurface(renderer, NameSurface);
        SDL_RenderCopy(renderer, NameTexture, NULL, &NameRect);
        SDL_DestroyTexture(NameTexture);
        SDL_FreeSurface(NameSurface);
        SDL_Surface *SurfaceShuilong =  IMG_Load("./external/image/ShuiLong_left.png");
        SDL_Texture *TextureShuilong = SDL_CreateTextureFromSurface(renderer, SurfaceShuilong);
        SDL_Rect RectShuilong = {.x=420, .y=300, .w=120, .h=120};
        SDL_RenderCopy(renderer, TextureShuilong, NULL, &RectShuilong);
        SDL_DestroyTexture(TextureShuilong);
        SDL_FreeSurface(SurfaceShuilong);
    }
    SDL_RenderPresent(renderer);
    TTF_CloseFont(font);
    TTF_Quit();
}