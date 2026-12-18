#include "common.h"

#include <string.h>

static char g_cached_effect_text[100] = {0};
static SDL_Texture* g_effect_text_texture = NULL;
static int g_effect_text_w = 0;
static int g_effect_text_h = 0;

char effectText[100];
int effectDelay;

static void ClearCachedEffectTexture(void)
{
    if (g_effect_text_texture != NULL)
    {
        SDL_DestroyTexture(g_effect_text_texture);
        g_effect_text_texture = NULL;
        g_effect_text_w = 0;
        g_effect_text_h = 0;
    }
    g_cached_effect_text[0] = '\0';
}

static void RenderCachedSurface(SDL_Surface* surface, const SDL_Rect* dst)
{
    SDL_Texture* tex = AssetGetTexture(surface);
    if (tex != NULL)
    {
        SDL_RenderCopy(renderer, tex, NULL, dst);
    }
}

static void RenderCachedPath(const char* path, const SDL_Rect* dst)
{
    SDL_Texture* tex = AssetLoadTexture(path);
    if (tex != NULL)
    {
        SDL_RenderCopy(renderer, tex, NULL, dst);
    }
}

void LoadDelay(void)
{
    SDL_SetRenderDrawColor(renderer, 30, 21, 19, 0xFF);
    SDL_RenderClear(renderer);
    SDL_Color parchment = {230, 213, 190, 255};
    AssetDrawTextAligned("地牢生成中...", 64, parchment, 180, WINDOW_HEIGHT / 2 - 42, 600, 80, 1);
    SDL_RenderPresent(renderer);
    SDL_Delay(420);
}

void DrawInterfaceMayi(void)
{
    SDL_Rect rect = {410, 285, 140, 140};
    RenderCachedPath("./external/image/Mayi_left.png", &rect);
    SDL_RenderPresent(renderer);
}

void DrawDeathInterface(void)
{
    BackgroundInit();
    SDL_Color crimson = {220, 72, 72, 255};
    SDL_Color bone = {238, 224, 198, 255};
    SDL_Color green = {120, 228, 138, 255};
    AssetDrawTextAligned("你倒下了", 86, crimson, 180, 110, 600, 108, 1);
    AssetDrawTextAligned("空格键 ： 重新挑战", 42, green, 200, 320, 560, 52, 1);
    AssetDrawTextAligned("ESC ： 退出游戏", 42, bone, 200, 415, 560, 52, 1);
    SDL_RenderPresent(renderer);
}

void DrawTittle(void)
{
    SDL_Color title_col = {244, 228, 196, 255};
    SDL_Color sub_col = {194, 70, 64, 255};
    AssetDrawTextAligned("蚂蚁的结合", 92, title_col, 150, 68, 660, 112, 1);
    AssetDrawTextAligned("THE BINDING OF MAYI", 28, sub_col, 220, 188, 520, 34, 1);
    SDL_RenderPresent(renderer);
}

void DrawHintText(void)
{
    SDL_Color bone = {246, 234, 206, 255};
    AssetDrawTextAligned("按  空格键  开始冒险", 44, bone, 180, 485, 600, 58, 1);
    SDL_RenderPresent(renderer);
}

static void DrawGroundShadow(int x, int y, int w, int h)
{
    int sw = (w * 7) / 10;
    int sh = (h > 60) ? 14 : 9;
    int sx = x + (w - sw) / 2;
    int sy = y + h - sh + 2;
    SDL_SetRenderDrawColor(renderer, 20, 13, 11, 72);
    SDL_Rect core = {sx + 3, sy, sw - 6, sh};
    SDL_RenderFillRect(renderer, &core);
    SDL_Rect mid = {sx, sy + 2, sw, sh - 4};
    SDL_RenderFillRect(renderer, &mid);
}

static double GetDoorAngle(const Square* square)
{
    if (room == NULL || square->type != Door || square->DetailType == Portal)
    {
        return 0.0;
    }
    if (square->y == 0) return 0.0;
    if (square->x == room->RoomWidth - 1) return 90.0;
    if (square->y == room->RoomHeight - 1) return 180.0;
    if (square->x == 0) return 270.0;
    return 0.0;
}

void DrawSquare(Square* square)
{
    SDL_Rect rect = {
        ROOM_RENDER_X + square->x * SQUARE_SIZE,
        ROOM_RENDER_Y + square->y * SQUARE_SIZE,
        SQUARE_SIZE,
        SQUARE_SIZE
    };
    double angle = GetDoorAngle(square);
    SDL_Texture* tex = AssetGetTexture(square->surface);
    if (tex != NULL)
    {
        if (angle != 0.0)
        {
            SDL_RenderCopyEx(renderer, tex, NULL, &rect, angle, NULL, SDL_FLIP_NONE);
        }
        else
        {
            SDL_RenderCopy(renderer, tex, NULL, &rect);
        }
    }
    if (square->DetailType == HideDoor && square->IsOpen)
    {
        SDL_Texture* hide_tex = AssetLoadTexture("./external/image/HideDoor.png");
        if (hide_tex != NULL)
        {
            SDL_RenderCopyEx(renderer, hide_tex, NULL, &rect, angle, NULL, SDL_FLIP_NONE);
        }
    }
    if (square->type == Floor && room != NULL)
    {
        if (square->y == 1)
        {
            SDL_SetRenderDrawColor(renderer, 18, 12, 10, 58);
            SDL_Rect sh = {rect.x, rect.y, rect.w, 8};
            SDL_RenderFillRect(renderer, &sh);
        }
        if (square->y == room->RoomHeight - 2)
        {
            SDL_SetRenderDrawColor(renderer, 18, 12, 10, 42);
            SDL_Rect sh = {rect.x, rect.y + rect.h - 6, rect.w, 6};
            SDL_RenderFillRect(renderer, &sh);
        }
        if (square->x == 1)
        {
            SDL_SetRenderDrawColor(renderer, 18, 12, 10, 48);
            SDL_Rect sh = {rect.x, rect.y, 7, rect.h};
            SDL_RenderFillRect(renderer, &sh);
        }
        if (square->x == room->RoomWidth - 2)
        {
            SDL_SetRenderDrawColor(renderer, 18, 12, 10, 48);
            SDL_Rect sh = {rect.x + rect.w - 7, rect.y, 7, rect.h};
            SDL_RenderFillRect(renderer, &sh);
        }
    }
}

void DrawEntity(Entity* entity)
{
    SDL_Rect rect = {
        ROOM_RENDER_X + entity->x,
        ROOM_RENDER_Y + entity->y,
        entity->w,
        entity->h
    };
    if (entity->type == monster || entity->type == boss || entity->type == prop || entity->type == BombEntity)
    {
        DrawGroundShadow(rect.x, rect.y, rect.w, rect.h);
    }
    RenderCachedSurface(entity->surface, &rect);

    if (entity->HaveCondition)
    {
        SDL_Rect price_rect = {
            ROOM_RENDER_X + entity->x + SQUARE_SIZE / 2,
            ROOM_RENDER_Y + entity->y + SQUARE_SIZE,
            SQUARE_SIZE / 2,
            SQUARE_SIZE / 2
        };
        RenderCachedPath("./external/image/CoinEntity.png", &price_rect);

        char price[16];
        snprintf(price, sizeof(price), "%d", entity->ConditionValue);
        SDL_Color white = {255, 255, 255, 255};
        AssetDrawTextAligned(price, 32, white, ROOM_RENDER_X + entity->x, ROOM_RENDER_Y + entity->y + SQUARE_SIZE, SQUARE_SIZE / 2, SQUARE_SIZE / 2, 1);
    }

    if (entity->type == boss && entity->hp_max > 0)
    {
        int hp_clamped = entity->hp > 0 ? entity->hp : 0;
        SDL_SetRenderDrawColor(renderer, 25, 25, 25, 230);
        SDL_Rect boss_hp_bg = {ROOM_RENDER_X + 2 * SQUARE_SIZE, ROOM_RENDER_Y + SQUARE_SIZE / 5, 500, 26};
        SDL_RenderFillRect(renderer, &boss_hp_bg);

        SDL_SetRenderDrawColor(renderer, 220, 40, 40, 255);
        SDL_Rect boss_hp = {ROOM_RENDER_X + 2 * SQUARE_SIZE + 2, ROOM_RENDER_Y + SQUARE_SIZE / 5 + 2, (hp_clamped * 496) / entity->hp_max, 22};
        SDL_RenderFillRect(renderer, &boss_hp);

        SDL_SetRenderDrawColor(renderer, 230, 200, 140, 255);
        SDL_RenderDrawRect(renderer, &boss_hp_bg);
    }
}

void DrawEntities(EntityList* entities)
{
    Entity* entity = entities->head;
    while (entity != NULL)
    {
        DrawEntity(entity);
        entity = entity->next;
    }
}

void DrawPlayerIcon(void)
{
    SDL_Color white = {255, 255, 255, 255};
    int heart_slot = 0;

    for (int i = 0; i < player->hp_max; i += 2)
    {
        const char* heart_path = "./external/image/spare_hp.png";
        if (i < player->hp)
        {
            heart_path = (player->hp - i >= 2) ? "./external/image/full_hp.png" : "./external/image/half_hp.png";
        }
        SDL_Rect rect = {ROOM_RENDER_X + heart_slot * 30, 16, 28, 28};
        RenderCachedPath(heart_path, &rect);
        heart_slot++;
    }

    if (player->HaveSoulHeart)
    {
        for (int i = 0; i < player->SoulHeartValue; i += 2)
        {
            const char* sh_path = (player->SoulHeartValue - i >= 2) ? "./external/image/full_sh.png" : "./external/image/half_sh.png";
            SDL_Rect rect = {ROOM_RENDER_X + heart_slot * 30, 16, 28, 28};
            RenderCachedPath(sh_path, &rect);
            heart_slot++;
        }
    }

    if (player->HaveBlackHeart)
    {
        for (int i = 0; i < player->BlackHeartValue; i += 2)
        {
            const char* bh_path = (player->BlackHeartValue - i >= 2) ? "./external/image/full_bh.png" : "./external/image/half_bh.png";
            SDL_Rect rect = {ROOM_RENDER_X + heart_slot * 30, 16, 28, 28};
            RenderCachedPath(bh_path, &rect);
            heart_slot++;
        }
    }

    char count_buf[16];

    SDL_Rect rect_money = {8, ROOM_RENDER_Y + SQUARE_SIZE, 28, 28};
    RenderCachedPath("./external/image/CoinIcon.png", &rect_money);
    snprintf(count_buf, sizeof(count_buf), "%02d", player->Money);
    AssetDrawTextAligned(count_buf, 28, white, 42, ROOM_RENDER_Y + SQUARE_SIZE, 56, 28, 0);

    SDL_Rect rect_bomb = {8, ROOM_RENDER_Y + SQUARE_SIZE + 38, 28, 28};
    RenderCachedPath("./external/image/BombIcon.png", &rect_bomb);
    snprintf(count_buf, sizeof(count_buf), "%02d", player->BombNumber);
    AssetDrawTextAligned(count_buf, 28, white, 42, ROOM_RENDER_Y + SQUARE_SIZE + 38, 56, 28, 0);

    SDL_Rect rect_key = {8, ROOM_RENDER_Y + SQUARE_SIZE + 76, 28, 28};
    RenderCachedPath("./external/image/KeyIcon.png", &rect_key);
    snprintf(count_buf, sizeof(count_buf), "%02d", player->KeyNumber);
    AssetDrawTextAligned(count_buf, 28, white, 42, ROOM_RENDER_Y + SQUARE_SIZE + 76, 56, 28, 0);

    if (player->PlayerProp != NULL)
    {
        SDL_Rect prop_rect = {6, 6, 72, 72};
        RenderCachedSurface(player->PlayerProp->surface, &prop_rect);
        if (player->PlayerProp->chargeValue > 0)
        {
            SDL_Rect charge_bg = {82, 6, 10, 72};
            SDL_SetRenderDrawColor(renderer, 90, 90, 90, 255);
            SDL_RenderFillRect(renderer, &charge_bg);

            int seg_h = 72 / player->PlayerProp->chargeValue;
            int charged = player->PlayerProp->chargeValue - player->PlayerProp->DelayTime;
            if (charged < 0)
            {
                charged = 0;
            }
            for (int i = 0; i < charged; i++)
            {
                SDL_SetRenderDrawColor(renderer, 60, 225, 95, 255);
                SDL_Rect seg = {83, 6 + (player->PlayerProp->chargeValue - 1 - i) * seg_h + 1, 8, seg_h - 2};
                SDL_RenderFillRect(renderer, &seg);
            }
            SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
            for (int i = 1; i < player->PlayerProp->chargeValue; i++)
            {
                SDL_Rect div = {82, 6 + i * seg_h, 10, 1};
                SDL_RenderFillRect(renderer, &div);
            }
        }
    }

    if (player->PlayerTrinket != NULL)
    {
        SDL_Rect trinket_rect = {6, WINDOW_HEIGHT - 76, 70, 70};
        RenderCachedSurface(player->PlayerTrinket->surface, &trinket_rect);
    }

    if (player->PlayerCard != NULL)
    {
        SDL_Rect card_rect = {WINDOW_WIDTH - 76, WINDOW_HEIGHT - 76, 70, 70};
        RenderCachedSurface(player->PlayerCard->surface, &card_rect);
    }
}

void DrawInvincible(void)
{
    if (InvincibleTime % 10 != 0)
    {
        SDL_Rect rect = {ROOM_RENDER_X + player->x, ROOM_RENDER_Y + player->y, player->w, player->h};
        DrawGroundShadow(rect.x, rect.y, rect.w, rect.h);
        RenderCachedSurface(player->surface, &rect);
    }
    if (InvincibleTime > 0)
    {
        InvincibleTime--;
    }
}

void DrawPlayer(void)
{
    if (player->IsInvincible)
    {
        DrawInvincible();
    }
    else
    {
        SDL_Rect rect = {ROOM_RENDER_X + player->x, ROOM_RENDER_Y + player->y, player->w, player->h};
        DrawGroundShadow(rect.x, rect.y, rect.w, rect.h);
        RenderCachedSurface(player->surface, &rect);
    }
}

void DrawPlayerProps(void)
{
    Entity* target = player->props.head;
    while (target != NULL)
    {
        if (target->DetailType == BrotherBobby || target->DetailType == HaloOfFiles)
        {
            SDL_Rect rect = {ROOM_RENDER_X + target->x, ROOM_RENDER_Y + target->y, target->w, target->h};
            RenderCachedSurface(target->surface, &rect);
        }
        target = target->next;
    }
}

void DrawPickUpPropEffect(void)
{
    if (effectDelay <= 0 || effectText[0] == '\0')
    {
        if (g_effect_text_texture != NULL)
        {
            ClearCachedEffectTexture();
        }
        return;
    }

    if (g_effect_text_texture == NULL || strcmp(g_cached_effect_text, effectText) != 0)
    {
        ClearCachedEffectTexture();
        SDL_Color cream = {250, 236, 198, 255};
        SDL_Color ink = {30, 21, 19, 255};
        SDL_Surface* surf = AssetRenderOutlinedText(effectText, 34, cream, ink, 2);
        if (surf != NULL)
        {
            g_effect_text_texture = SDL_CreateTextureFromSurface(renderer, surf);
            g_effect_text_w = surf->w;
            g_effect_text_h = surf->h;
            SDL_FreeSurface(surf);
            strncpy(g_cached_effect_text, effectText, sizeof(g_cached_effect_text) - 1);
            g_cached_effect_text[sizeof(g_cached_effect_text) - 1] = '\0';
        }
    }

    if (g_effect_text_texture != NULL)
    {
        int draw_h = 38;
        int draw_w = (g_effect_text_h > 0) ? (g_effect_text_w * draw_h / g_effect_text_h) : 360;
        if (draw_w > 640)
        {
            draw_w = 640;
        }
        int draw_x = ROOM_RENDER_X + (COMMON_ROOM_WIDTH * SQUARE_SIZE - draw_w) / 2;
        int draw_y = ROOM_RENDER_Y + SQUARE_SIZE + 12;

        SDL_SetRenderDrawColor(renderer, 30, 21, 19, 195);
        SDL_Rect banner_bg = {draw_x - 18, draw_y - 6, draw_w + 36, draw_h + 12};
        SDL_RenderFillRect(renderer, &banner_bg);
        SDL_SetRenderDrawColor(renderer, 217, 166, 56, 220);
        SDL_RenderDrawRect(renderer, &banner_bg);

        SDL_Rect dst = {draw_x, draw_y, draw_w, draw_h};
        SDL_RenderCopy(renderer, g_effect_text_texture, NULL, &dst);
    }

    effectDelay--;
    if (effectDelay <= 0)
    {
        ClearCachedEffectTexture();
        effectText[0] = '\0';
    }
}

void DrawPlayerSelect(void)
{
    BackgroundInit();
    SDL_Color bone = {246, 234, 206, 255};
    SDL_Color gold = {242, 202, 112, 255};

    SDL_Rect left_rect = {300, 485, 84, 84};
    RenderCachedPath("./external/image/LEFT.png", &left_rect);
    SDL_Rect right_rect = {576, 485, 84, 84};
    RenderCachedPath("./external/image/RIGHT.png", &right_rect);

    const char* name = "蚂蚁 · Mayi";
    const char* sprite = "./external/image/Mayi_left.png";
    const char* stats = "生命 3  |  移速 10  |  均衡型";

    if (PlayerType == 1)
    {
        name = "大牛 · Niu";
        sprite = "./external/image/Niu_left.png";
        stats = "生命 5  |  移速 8  |  高血坦克";
    }
    else if (PlayerType == 2)
    {
        name = "水龙 · ShuiLong";
        sprite = "./external/image/ShuiLong_left.png";
        stats = "生命 2  |  飞行  |  高频连射";
    }

    AssetDrawTextAligned("选择冒险角色", 30, gold, 230, 32, 500, 36, 1);
    AssetDrawTextAligned(name, 74, bone, 150, 92, 660, 92, 1);

    SDL_Rect avatar_rect = {408, 235, 144, 144};
    RenderCachedPath(sprite, &avatar_rect);

    AssetDrawTextAligned(stats, 30, gold, 180, 405, 600, 38, 1);
    AssetDrawTextAligned("← / → 切换角色      空格键 确认出发", 24, bone, 180, 585, 600, 30, 1);

    SDL_RenderPresent(renderer);
}
