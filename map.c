
#include "common.h"

extern int InvincibleTime;
extern bool IsRunning;

Room* CreateBeginningRoom()
{
    Room *room = (Room*)calloc(1,sizeof(Room));
    room->type = InitialRoom;
    return RoomInit(room);
}

Room* RoomInit(Room* room)
{
    if(room == NULL) return NULL;
    if (room->type == InitialRoom)
    {
        return CreateInitialRoom(room);
    }

}

void LoadSquares(Room* room,SDL_Renderer* renderer)
{
    for (int i = 0 ; i < room->RoomHeight ; i++)
    {
        for (int j = 0 ; j < room->RoomWidth ; j++)
        {
            DrawSquare(&(room->Squares[i][j]),renderer);
        }
    }
}

void LoadEntities(Room* room,SDL_Renderer* renderer)
{
    if (room == NULL) return;
    if (room->type == InitialRoom)
    {

    }
    DrawEntities(&(room->entities),renderer);
}


Room* CreateInitialRoom(Room* room)
{
    room->IsVisible = true;
    room->RoomWidth = COMMON_ROOM_WIDTH;
    room->RoomHeight = COMMON_ROOM_HEIGHT;
    room->D = NULL;
    room->U = NULL;
    room->L = NULL;
    room->R = NULL;
    room->Squares = calloc(room->RoomHeight, sizeof(*room->Squares));
    for (int i = 0 ; i < room->RoomHeight ; i++)
    {
        room->Squares[i] = calloc(room->RoomWidth,sizeof(Square));
        for (int j = 0 ; j < room->RoomWidth ; j++)
        {
            if (i == 0 || i == room->RoomHeight-1|| j == 0 || j == room->RoomWidth-1)
            {
                room->Squares[i][j].type = wall;
                room->Squares[i][j].surface = IMG_Load("./external/image/wall1.png");
                room->Squares[i][j].IsReach = false;
            }else
            {
                room->Squares[i][j].type = floor;
                room->Squares[i][j].surface = IMG_Load("./external/image/floor2.png");
                room->Squares[i][j].IsReach = true;
            }
            room->Squares[i][j].x = j;
            room->Squares[i][j].y = i;
        }
    }
    AppendEntity(&(room->entities),InitPlayer(room));
    AppendEntity(&(room->entities),CreateEntity(monster,room));
    return room;
}

void DoEntity(Room* room)
{
    Entity* target = room->entities.head;
    while (target != NULL)
    {
        MoveEntity(room,target);
        if (target->type == buffet)
        {
            if (target->DelayTime == 0)
            {
                RemoveEntity(&(room->entities),QueryEntity(&(room->entities),target->ID));
            }
            target->DelayTime--;
        }
        target = target->next;
    }
}

void MoveEntity(Room* room,Entity* target)
{
    if (target->type == player )
    {
        MovePlayer(room,target);
    }
    else if (target->type == buffet )
    {
        MoveBuffet(room,target);
    }
}

void FreeRoom(Room* room)
{
    FreeEntity(&(room->entities));
    for (int i = 0 ; i < room->RoomHeight ; i++)
    {
        free(room->Squares[i]);
    }
    free(room->Squares);
    free(room);
}

void DetectEntity(Room* room)
{
    DetectPlayer(room);
}

bool JudgeCrash(Entity* a, Entity* b)
{
    if (a->x < b->x + b->w && a->x + a->w > b->x && a->y < b->y + b->h && a->y + a->h > b->y) {
        return true;
    }
    return false;
}

void DetectPlayer(Room* room)
{
    Entity* player = room->entities.head;
    Entity* TargetEntity = player->next;
    while (TargetEntity != NULL)
    {
        if (JudgeCrash(player,TargetEntity))
        {
            if (!player->IsInvincible)
            {
                if (TargetEntity->CanHurt)
                {
                    player->hp -= TargetEntity->HurtValue;
                    player->IsInvincible = true;
                    InvincibleTime = 120;
                    if (player->hp <= 0)
                    {
                        IsRunning = false;
                    }
                }
            }
        }
        TargetEntity = TargetEntity->next;
    }
    if (InvincibleTime == 0)player->IsInvincible = false;
}

void MovePlayer(Room* room,Entity* target)
{
    if (target->vx == 0 && target->vy == 0 && target->ax == 0 &&target->ay == 0)return;
    if (target->MoveWay == Straight)
    {
        if (target->ax == 0)
        {
            if (target->vx < 0)
            {
                target->vx += ACC_SPEED;
            }else if (target->vx > 0)
            {
                target->vx -= ACC_SPEED;
            }
        }else
        {
            if (ABS(target->vx) < target->MoveSpeedLimit)
            {
                target->vx += target->ax;
            }
        }
        if (target->ay == 0)
        {
            if (target->vy < 0)
            {
                target->vy += ACC_SPEED;
            }else if (target->vy > 0)
            {
                target->vy -= ACC_SPEED;
            }
        }else
        {
            if (ABS(target->vy) < target->MoveSpeedLimit)
            {
                target->vy += target->ay;
            }
        }
        target->x += target->vx;
        target->y += target->vy;
        if (!JudgeLocationValid(room,target))
        {
            target->x -= target->vx;
            target->y -= target->vy;
        }
        target->ax = 0;
        target->ay = 0;
    }
}

void MoveBuffet(Room* room,Entity* target)
{
    if (target->MoveWay == Straight)
    {
        target->x += target->vx;
        target->y += target->vy;
        if (!JudgeLocationValid(room,target))
        {
            target->DelayTime = 0;
        }
    }
}

void IsLimitValue(int *value, const int limit)
{
    if (ABS(*value) < limit)return;
    if (*value > 0)
    {
        *value = limit;
    }else
    {
        *value = -limit;
    }
}