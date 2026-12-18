#include "common.h"

#include <string.h>

typedef struct
{
    Room* room;
    int gx;
    int gy;
} GridNode;

void ComputeMapGridCoordinates(Map* target_map)
{
    if (target_map == NULL || target_map->head == NULL)
    {
        return;
    }

    Room* r = target_map->head;
    while (r != NULL)
    {
        r->HasGridPos = false;
        r->GridX = 0;
        r->GridY = 0;
        r = r->next;
    }

    GridNode queue[64];
    int qhead = 0;
    int qtail = 0;

    target_map->head->HasGridPos = true;
    target_map->head->GridX = 0;
    target_map->head->GridY = 0;
    queue[qtail++] = (GridNode){target_map->head, 0, 0};

    while (qhead < qtail)
    {
        GridNode cur = queue[qhead++];
        Room* neighbors[4] = {cur.room->U, cur.room->D, cur.room->L, cur.room->R};
        int dx[4] = {0, 0, -1, 1};
        int dy[4] = {-1, 1, 0, 0};

        for (int i = 0; i < 4; i++)
        {
            Room* nb = neighbors[i];
            if (nb != NULL && !nb->HasGridPos && qtail < 64)
            {
                nb->HasGridPos = true;
                nb->GridX = cur.gx + dx[i];
                nb->GridY = cur.gy + dy[i];
                queue[qtail++] = (GridNode){nb, nb->GridX, nb->GridY};
            }
        }
    }
}

static bool IsAdjacentToVisited(const Room* target)
{
    if (target == NULL)
    {
        return false;
    }
    if (target->U != NULL && target->U->IsVisited) return true;
    if (target->D != NULL && target->D->IsVisited) return true;
    if (target->L != NULL && target->L->IsVisited) return true;
    if (target->R != NULL && target->R->IsVisited) return true;
    return false;
}

static SDL_Color GetMinimapRoomColor(const Room* target, bool is_current)
{
    if (is_current)
    {
        return (SDL_Color){245, 240, 215, 255};
    }
    if (!target->IsVisited)
    {
        return (SDL_Color){60, 62, 72, 200};
    }

    switch (target->type)
    {
    case InitialRoom:
        return (SDL_Color){135, 165, 195, 245};
    case BossRoom:
        return (SDL_Color){210, 52, 52, 255};
    case BonusRoom:
        return (SDL_Color){225, 185, 55, 255};
    case StoreRoom:
        return (SDL_Color){65, 185, 195, 255};
    case CurseRoom:
        return (SDL_Color){145, 60, 175, 255};
    case Library:
        return (SDL_Color){195, 125, 65, 255};
    case HideRoom:
        return (SDL_Color){190, 110, 245, 255};
    case EndRoom:
        return (SDL_Color){75, 205, 115, 255};
    default:
        return (SDL_Color){120, 125, 138, 240};
    }
}

static const char* GetRoomTypeLabel(RoomType type)
{
    switch (type)
    {
    case InitialRoom: return "初始房";
    case CommonRoom: return "战斗房";
    case BossRoom: return "Boss房";
    case BonusRoom: return "宝箱房";
    case CurseRoom: return "诅咒房";
    case StoreRoom: return "商店";
    case HideRoom: return "隐藏房";
    case Library: return "图书馆";
    case EndRoom: return "终点圣殿";
    default: return "房间";
    }
}

static int GetCurrentFloorNumber(void)
{
    if (map == map1) return 1;
    if (map == map2) return 2;
    if (map == map3) return 3;
    if (map == map4) return 4;
    return 1;
}

static void DrawMinimap(bool expanded)
{
    if (map == NULL || room == NULL)
    {
        return;
    }

    int panel_w = expanded ? 210 : 96;
    int panel_h = expanded ? 180 : 112;
    int panel_x = WINDOW_WIDTH - panel_w - 4;
    int panel_y = 6;

    SDL_SetRenderDrawColor(renderer, 16, 18, 24, expanded ? 225 : 200);
    SDL_Rect bg = {panel_x, panel_y, panel_w, panel_h};
    SDL_RenderFillRect(renderer, &bg);
    SDL_SetRenderDrawColor(renderer, 115, 108, 95, 220);
    SDL_RenderDrawRect(renderer, &bg);

    int cell_w = expanded ? 22 : 14;
    int cell_h = expanded ? 16 : 10;
    int step_x = cell_w + 3;
    int step_y = cell_h + 3;
    int center_x = panel_x + panel_w / 2 - cell_w / 2;
    int center_y = panel_y + panel_h / 2 - cell_h / 2 + 4;

    Room* r = map->head;
    while (r != NULL)
    {
        if (!r->HasGridPos)
        {
            r = r->next;
            continue;
        }
        bool is_current = (r == room);
        bool reveal_secret = (r->type != HideRoom) || r->IsVisited || r->IsVisible;
        bool visible = is_current || r->IsVisited || (reveal_secret && IsAdjacentToVisited(r));
        if (!visible)
        {
            r = r->next;
            continue;
        }

        int rx = center_x + (r->GridX - room->GridX) * step_x;
        int ry = center_y + (r->GridY - room->GridY) * step_y;
        if (rx < panel_x + 4 || rx + cell_w > panel_x + panel_w - 4 ||
            ry < panel_y + 18 || ry + cell_h > panel_y + panel_h - 4)
        {
            r = r->next;
            continue;
        }

        SDL_Color col = GetMinimapRoomColor(r, is_current);
        SDL_SetRenderDrawColor(renderer, col.r, col.g, col.b, col.a);
        SDL_Rect cell = {rx, ry, cell_w, cell_h};
        SDL_RenderFillRect(renderer, &cell);

        if (is_current)
        {
            SDL_SetRenderDrawColor(renderer, 255, 215, 80, 255);
        }
        else if (r->IsVisited)
        {
            SDL_SetRenderDrawColor(renderer, 30, 32, 40, 255);
        }
        else
        {
            SDL_SetRenderDrawColor(renderer, 140, 145, 160, 200);
        }
        SDL_RenderDrawRect(renderer, &cell);

        r = r->next;
    }

    SDL_Color title_col = {230, 215, 185, 255};
    AssetDrawTextAligned(expanded ? "全层地图 (TAB)" : "小地图 (TAB)", 15, title_col, panel_x + 4, panel_y + 2, panel_w - 8, 16, 1);
}

static void DrawStatsHud(void)
{
    if (player == NULL)
    {
        return;
    }

    int panel_x = 4;
    int panel_y = ROOM_RENDER_Y + SQUARE_SIZE + 124;
    int panel_w = 96;
    int panel_h = 156;

    SDL_SetRenderDrawColor(renderer, 22, 18, 17, 195);
    SDL_Rect bg = {panel_x, panel_y, panel_w, panel_h};
    SDL_RenderFillRect(renderer, &bg);
    SDL_SetRenderDrawColor(renderer, 118, 96, 78, 215);
    SDL_RenderDrawRect(renderer, &bg);

    SDL_Color hdr = {238, 212, 152, 255};
    SDL_Color txt = {236, 228, 214, 255};
    SDL_Color accent = {130, 218, 248, 255};

    AssetDrawTextAligned("角色属性", 16, hdr, panel_x + 4, panel_y + 6, panel_w - 8, 18, 1);

    char line[32];
    int tear_rate = (player->ShootSpeed > 0) ? (120 / player->ShootSpeed) : 30;

    snprintf(line, sizeof(line), "攻击  %d", player->DamageValue);
    AssetDrawTextAligned(line, 16, txt, panel_x + 8, panel_y + 29, panel_w - 14, 19, 0);

    snprintf(line, sizeof(line), "移速  %d", player->MoveSpeedLimit);
    AssetDrawTextAligned(line, 16, txt, panel_x + 8, panel_y + 51, panel_w - 14, 19, 0);

    snprintf(line, sizeof(line), "射速  %d", tear_rate);
    AssetDrawTextAligned(line, 16, txt, panel_x + 8, panel_y + 73, panel_w - 14, 19, 0);

    snprintf(line, sizeof(line), "射程  %d", player->ShootRange);
    AssetDrawTextAligned(line, 16, txt, panel_x + 8, panel_y + 95, panel_w - 14, 19, 0);

    if (player->CanFly)
    {
        AssetDrawTextAligned("飞行  开启", 15, accent, panel_x + 8, panel_y + 117, panel_w - 14, 18, 0);
    }
    if (player->SynergyFlags != 0)
    {
        const char* syn_label = "协同激活";
        if ((player->SynergyFlags & SYNERGY_TRIPLE_BLOOD) != 0) syn_label = "三向血泪";
        else if ((player->SynergyFlags & SYNERGY_FUNGI_OVERDRIVE) != 0) syn_label = "菌菇过载";
        else if ((player->SynergyFlags & SYNERGY_DARK_PACT) != 0) syn_label = "暗影契约";
        else if ((player->SynergyFlags & SYNERGY_SWARM_LORD) != 0) syn_label = "虫群领主";
        AssetDrawTextAligned(syn_label, 15, (SDL_Color){250, 190, 92, 255}, panel_x + 6, panel_y + 135, panel_w - 12, 18, 1);
    }
}

static void DrawTopAndSideInfo(void)
{
    int floor_no = GetCurrentFloorNumber();
    char header[96];
    if (floor_no <= 3)
    {
        snprintf(header, sizeof(header), "第 %d/3 层 · %s · 种子 %06X", floor_no, GetRoomTypeLabel(room->type), RunSeed & 0xFFFFFFu);
    }
    else
    {
        snprintf(header, sizeof(header), "终点圣殿 · 种子 %06X", RunSeed & 0xFFFFFFu);
    }
    SDL_Color gold = {240, 224, 182, 255};
    AssetDrawTextAligned(header, 19, gold, 445, 18, 405, 24, 2);

    SDL_Color hint_col = {196, 186, 172, 235};
    int rx = WINDOW_WIDTH - 100;
    AssetDrawTextAligned("ESC 暂停", 15, hint_col, rx, 130, 96, 17, 1);
    AssetDrawTextAligned("M 静音", 15, hint_col, rx, 152, 96, 17, 1);
    AssetDrawTextAligned("TAB 地图", 15, hint_col, rx, 174, 96, 17, 1);

    if (room != NULL && room->type == EndRoom)
    {
        SDL_Color clear_col = {138, 242, 154, 255};
        const char* prompt = (player->PlayerCard != NULL && player->PlayerCard->DetailType == Cbook)
            ? "按 Q 研读《C语言圣经》完成通关！"
            : "拾取《C语言圣经》后按 Q 通关！";
        AssetDrawTextAligned(prompt, 24, clear_col, ROOM_RENDER_X + 60, ROOM_RENDER_Y + COMMON_ROOM_HEIGHT * SQUARE_SIZE - 44, 630, 28, 1);
    }
}

void DrawGameHud(void)
{
    const Uint8* key_state = SDL_GetKeyboardState(NULL);
    bool expanded_map = key_state[SDL_SCANCODE_TAB] != 0;

    DrawStatsHud();
    DrawTopAndSideInfo();
    DrawMinimap(expanded_map);
}

void DrawPauseOverlay(void)
{
    SDL_SetRenderDrawColor(renderer, 18, 13, 12, 185);
    SDL_Rect full = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
    SDL_RenderFillRect(renderer, &full);

    SDL_Rect box = {220, 110, 520, 400};
    SDL_SetRenderDrawColor(renderer, 46, 35, 30, 245);
    SDL_RenderFillRect(renderer, &box);
    SDL_SetRenderDrawColor(renderer, 217, 166, 56, 255);
    SDL_RenderDrawRect(renderer, &box);

    SDL_Color title_col = {246, 232, 198, 255};
    SDL_Color item_col = {238, 230, 216, 255};
    SDL_Color sub_col = {196, 184, 168, 255};

    AssetDrawTextAligned("已暂停", 64, title_col, box.x + 20, box.y + 22, box.w - 40, 72, 1);

    char seed_line[64];
    snprintf(seed_line, sizeof(seed_line), "第 %d 层   |   种子 %06X", GetCurrentFloorNumber(), RunSeed & 0xFFFFFFu);
    AssetDrawTextAligned(seed_line, 22, sub_col, box.x + 20, box.y + 106, box.w - 40, 28, 1);

    AssetDrawTextAligned("ESC / 空格 ： 继续游戏", 28, item_col, box.x + 40, box.y + 158, box.w - 80, 34, 1);
    AssetDrawTextAligned("R ： 重新开始", 28, item_col, box.x + 40, box.y + 204, box.w - 80, 34, 1);
    AssetDrawTextAligned(AudioIsMuted() ? "M ： 开启音效" : "M ： 静音", 28, item_col, box.x + 40, box.y + 250, box.w - 80, 34, 1);
    AssetDrawTextAligned("Q ： 退出游戏", 28, (SDL_Color){236, 108, 102, 255}, box.x + 40, box.y + 296, box.w - 80, 34, 1);
    AssetDrawTextAligned("WASD 移动 · 方向键 射击 · E 炸弹 · Q 卡牌", 18, sub_col, box.x + 20, box.y + 354, box.w - 40, 24, 1);

    SDL_RenderPresent(renderer);
}

int RunPauseMenu(void)
{
    DrawPauseOverlay();

    while (true)
    {
        Uint32 frame_start = SDL_GetTicks();
        while (SDL_PollEvent(&op))
        {
            if (op.type == SDL_QUIT)
            {
                return 2;
            }
            if (op.type == SDL_KEYDOWN)
            {
                SDL_Keycode key = op.key.keysym.sym;
                if (key == SDLK_ESCAPE || key == SDLK_SPACE)
                {
                    return 0;
                }
                if (key == SDLK_r)
                {
                    return 1;
                }
                if (key == SDLK_q)
                {
                    return 2;
                }
                if (key == SDLK_m)
                {
                    AudioToggleMute();
                    DrawPauseOverlay();
                }
            }
        }
        Uint32 elapsed = SDL_GetTicks() - frame_start;
        if (elapsed < FRAME_DELAY)
        {
            SDL_Delay(FRAME_DELAY - elapsed);
        }
    }
}

void DrawVictoryInterface(void)
{
    SDL_SetRenderDrawColor(renderer, 34, 24, 21, 255);
    SDL_RenderClear(renderer);

    SDL_Rect frame = {150, 68, 660, 504};
    SDL_SetRenderDrawColor(renderer, 54, 41, 35, 255);
    SDL_RenderFillRect(renderer, &frame);
    SDL_SetRenderDrawColor(renderer, 217, 166, 56, 255);
    SDL_RenderDrawRect(renderer, &frame);

    SDL_Color gold = {246, 206, 98, 255};
    SDL_Color bone = {244, 232, 206, 255};
    SDL_Color green = {120, 232, 140, 255};
    SDL_Color red = {236, 108, 102, 255};

    AssetDrawTextAligned("通关成功！", 80, gold, frame.x + 40, frame.y + 26, frame.w - 80, 96, 1);

    const char* char_name = (PlayerType == 1) ? "大牛" : ((PlayerType == 2) ? "水龙" : "蚂蚁");
    Uint32 sec = (SDL_GetTicks() - RunStartTicks) / 1000u;

    char summary[128];
    snprintf(summary, sizeof(summary), "角色：%s   |   种子：%06X", char_name, RunSeed & 0xFFFFFFu);
    AssetDrawTextAligned(summary, 28, bone, frame.x + 30, frame.y + 150, frame.w - 60, 34, 1);

    snprintf(summary, sizeof(summary), "用时：%02u:%02u   |   攻击：%d   |   金币：%d", sec / 60u, sec % 60u, player ? player->DamageValue : 0, player ? player->Money : 0);
    AssetDrawTextAligned(summary, 26, bone, frame.x + 30, frame.y + 202, frame.w - 60, 32, 1);

    AssetDrawTextAligned("空格键 ： 再来一局", 42, green, frame.x + 60, frame.y + 312, frame.w - 120, 50, 1);
    AssetDrawTextAligned("ESC ： 退出游戏", 42, red, frame.x + 60, frame.y + 388, frame.w - 120, 50, 1);

    SDL_RenderPresent(renderer);
}
