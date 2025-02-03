//
// Created by 24125 on 25-1-15.
//
#include "common.h"
extern unsigned long long ID_LIBRARY;
extern Room* room;
extern Player* player;
extern bool IsRunning;
extern int InvincibleTime;

bool IsEmptyRoom(EntityList* entities)
{
    return entities->head == NULL;
}

void AppendEntity(EntityList* entities,Entity* entity)
{
    if(IsEmptyRoom(entities))
    {
        entities->head = entity;
        entities->tail = entity;
        entity->next = NULL;
        entity->prev = NULL;
    }else
    {
        entities->tail->next = entity;
        entity->prev = entities->tail;
        entities->tail = entity;
        entity->next = NULL;
    }
}

Entity* QueryEntity(EntityList* entities,unsigned long long targetID)
{
    Entity* target = entities->head;
    while(target != NULL)
    {
        if(target->ID == targetID)return target;
        target = target->next;
    }
    return NULL;
}

void RemoveEntity(EntityList* entities,Entity* entity)
{
    if(IsEmptyRoom(entities) || entity == NULL)return;
    if(entity->type == barrier)
    {
        room->Squares[entity->y/SQUARE_SIZE][entity->x/SQUARE_SIZE].IsReach = true;
    }
    if(entity->prev == NULL)
    {
        entities->head = entity->next;
    }else
    {
        entity->prev->next = entity->next;
    }
    if(entity->next == NULL)
    {
        entities->tail = entity->prev;
    }else
    {
        entity->next->prev = entity->prev;
    }
    free(entity);
}

void DisplaceEntity(EntityList* entities,Entity* entity)
{
    if(IsEmptyRoom(entities) || entity == NULL)return;
    if(entity->prev == NULL)
    {
        entities->head = entity->next;
    }else
    {
        entity->prev->next = entity->next;
    }
    if(entity->next == NULL)
    {
        entities->tail = entity->prev;
    }else
    {
        entity->next->prev = entity->prev;
    }
    entity->next = NULL;
    entity->prev = NULL;
}

void FreeEntity(EntityList* entities)
{
    Entity* entity = entities->head;
    while(entity != NULL)
    {
        Entity* temp = entity;
        entity = entity->next;
        SDL_FreeSurface(temp->surface);
        free(temp);
    }
}

void CreateEntities(Room* ROOM,EntityType (*entities)[COMMON_ROOM_WIDTH][2])
{
    for (int i = 0; i < COMMON_ROOM_HEIGHT; i++)
    {
        for (int j = 0; j < COMMON_ROOM_WIDTH; j++)
        {
            CreateEntity(entities[i][j][0],entities[i][j][1],ROOM,j,i);
        }
    }
}

void CreateEntity(EntityType type,int DetailType,Room* ROOM,int x,int y)
{
    switch (type)
    {
    case monster:
        CreateMonster(DetailType,ROOM,x,y);
        break;
    case barrier:
        CreateBarrier(DetailType,ROOM,x,y);
        break;
    case prop:
        CreateProp(DetailType,ROOM,x,y);
        break;
    }
}

void CreateBuffetPlayer()
{
    switch (player->BuffetType)
    {
        case CommonBuffetFriendly:
            CreateBuffetPlayer1();
            break;
        case BloodBuffet:
            CreateBloodBuffet();
            break;
        default:
            break;
    }
}

void CreateBuffetPlayer1()
{
    Entity* Buffet = calloc(1,sizeof(Entity));
    Buffet->type = buffet;
    Buffet->DetailType = CommonBuffetFriendly;
    Buffet->attr = player->attr;
    Buffet->ID = ID_LIBRARY++;
    Buffet->w = SQUARE_SIZE/5*2;
    Buffet->h = SQUARE_SIZE/5*2;
    Buffet->MoveSpeed = 10;
    Buffet->MoveWay = Straight;
    switch(player->ShootVector)
    {
    case U:
        Buffet->x = player->x+(player->w-Buffet->w)/2;
        Buffet->y = player->y-Buffet->h;
        Buffet->vy = -Buffet->MoveSpeed;
        break;
    case D:
        Buffet->x = player->x+(player->w-Buffet->w)/2;;
        Buffet->y = player->y+player->h;
        Buffet->vy = Buffet->MoveSpeed;
        break;
    case L:
        Buffet->x = player->x-Buffet->w;;
        Buffet->y = player->y+(player->h-Buffet->h)/2;
        Buffet->vx = -Buffet->MoveSpeed;
        break;
    case R:
        Buffet->x = player->x+player->w;;
        Buffet->y = player->y+(player->w-Buffet->w)/2;
        Buffet->vx = Buffet->MoveSpeed;
        break;
    }
    if (Buffet->vx == 0)Buffet->vx += player->vx;
    if (Buffet->vy == 0)Buffet->vy += player->vy;
    Buffet->facing = player->ShootVector;
    Buffet->IsMoveable = true;
    Buffet->IsTemporary = true;
    Buffet->DelayTime = player->ShootRange;
    Buffet->CanHurt = true;
    Buffet->DamageValue = player->DamageValue;
    Buffet->surface = IMG_Load("./external/image/CommonBuffetFriendly.png");
    AppendEntity(&(room->entities),Buffet);
}

void CreateBloodBuffet()
{
    Entity* Buffet = calloc(1,sizeof(Entity));
    Buffet->type = buffet;
    Buffet->DetailType = BloodBuffet;
    Buffet->attr = player->attr;
    Buffet->ID = ID_LIBRARY++;
    Buffet->w = SQUARE_SIZE/5*2;
    Buffet->h = SQUARE_SIZE/5*2;
    Buffet->MoveSpeed = 10;
    Buffet->MoveWay = Straight;
    switch(player->ShootVector)
    {
    case U:
        Buffet->x = player->x+(player->w-Buffet->w)/2;
        Buffet->y = player->y-Buffet->h;
        Buffet->vy = -Buffet->MoveSpeed;
        break;
    case D:
        Buffet->x = player->x+(player->w-Buffet->w)/2;;
        Buffet->y = player->y+player->h;
        Buffet->vy = Buffet->MoveSpeed;
        break;
    case L:
        Buffet->x = player->x-Buffet->w;;
        Buffet->y = player->y+(player->h-Buffet->h)/2;
        Buffet->vx = -Buffet->MoveSpeed;
        break;
    case R:
        Buffet->x = player->x+player->w;;
        Buffet->y = player->y+(player->w-Buffet->w)/2;
        Buffet->vx = Buffet->MoveSpeed;
        break;
    }
    if (Buffet->vx == 0)Buffet->vx += player->vx;
    if (Buffet->vy == 0)Buffet->vy += player->vy;
    Buffet->facing = player->ShootVector;
    Buffet->IsMoveable = true;
    Buffet->IsTemporary = true;
    Buffet->DelayTime = player->ShootRange;
    Buffet->CanHurt = true;
    Buffet->DamageValue = player->DamageValue;
    Buffet->surface = IMG_Load("./external/image/CommonBuffetHostile.png");
    AppendEntity(&(room->entities),Buffet);
}

void CreateBomb(BombType BombType)
{
    switch (BombType)
    {
        case CommonBomb:
            CreateCommonBomb();
            break;
        default:
            break;
    }
}

void CreateCommonBomb()
{
    Entity* Bomb = (Entity*)calloc(1,sizeof(Entity));
    Bomb->type = BombEntity;
    Bomb->DetailType = CommonBomb;
    Bomb->ID = ID_LIBRARY++;
    Bomb->DelayTime = 60;
    Bomb->x = player->x;
    Bomb->y = player->y;
    Bomb->w = SQUARE_SIZE;
    Bomb->h = SQUARE_SIZE;
    Bomb->DamageValue = 5;
    Bomb->surface = IMG_Load("./external/image/BombEntity.png");
    AppendEntity(&room->entities,Bomb);
}

void Blast(Entity* BlastSource)
{
    if (JudgePlayerInBombRange(BlastSource) && !player->IsInvincible)
    {
        PlayerHurt(1);
        if (player->PlayerTrinket&&player->PlayerTrinket->DetailType == SwallowCoin)
        {
            SwallowCoinEffect();
        }
    }
    Entity* target = room->entities.head;
    while (target!=NULL)
    {   if (target == BlastSource)
        {
            target =  target->next;
            continue;
        }
        if (JudgeTargetInBombRange(BlastSource,target))
        {
            if ((target->type == monster || target->type == boss) && !target->IsInvincible)
            {
                target->hp -= BlastSource->DamageValue;
            }else if (target->type == barrier && target->CanDestroy)
            {
                Entity* temp = target;
                target = target->next;
                if (temp->DetailType == BombRock)
                {
                    Blast(temp);
                }
                RemoveEntity(&room->entities,temp);
                continue;
            }
        }
        target = target->next;
    }
}

void BombBlast(Entity* bomb)
{
    if (JudgePlayerInBombRange(bomb) && !player->IsInvincible)
    {
        PlayerHurt(1);
        if (player->PlayerTrinket&&player->PlayerTrinket->DetailType == SwallowCoin)
        {
            SwallowCoinEffect();
        }
    }
    Entity* target = room->entities.head;
    while (target!=NULL)
    {
        if (JudgeTargetInBombRange(bomb,target))
        {
            if ((target->type == monster || target->type == boss) && !target->IsInvincible)
            {
                target->hp -= bomb->DamageValue;
            }else if (target->type == barrier && target->CanDestroy)
            {
                Entity* temp = target;
                target = target->next;
                if (temp->DetailType == BombRock)
                {
                    Blast(temp);
                }else if (temp->DetailType == ShopKeeper)
                {
                    CreateCoin(room,temp->x/SQUARE_SIZE,temp->y/SQUARE_SIZE);
                    CreateCoin(room,temp->x/SQUARE_SIZE,temp->y/SQUARE_SIZE+1);
                }
                RemoveEntity(&room->entities,temp);
                continue;
            }
        }
        target = target->next;
    }
    for (int i= 0; i < room->DoorNumber; i++)
    {
            if (room->door[i]->DetailType == HideDoor)
            {
                Square* Door = room->door[i];
                int bomb_x = bomb->x-SQUARE_SIZE;
                int bomb_y = bomb->y-SQUARE_SIZE;
                int bomb_w = 3*bomb->w;
                int bomb_h = 3*bomb->h;
                if (bomb_x < Door->x*SQUARE_SIZE + SQUARE_SIZE && bomb_x + bomb_w > Door->x*SQUARE_SIZE && bomb_y < Door->y*SQUARE_SIZE + SQUARE_SIZE && bomb_y + bomb_h > Door->y*SQUARE_SIZE) {
                    Door->IsOpen = true;
                    Room* tempRoom = RoomOfTheDoor(room->door[i],room);
                    for (int j = 0;j < tempRoom->DoorNumber;j++)
                    {
                        if (tempRoom -> door[j]->DetailType == HideDoor && RoomOfTheDoor(tempRoom -> door[j],tempRoom) == room)
                        {
                            tempRoom->door[j]->IsOpen = true;
                            tempRoom -> door[j]->IsReach = true;
                            break;
                        }
                    }
                }
            }
    }
    bomb->surface = IMG_Load("./external/image/BombBlast.png");
}

void CreateBarrier(BarrierType type,Room* ROOM,int x, int y)
{
    switch (type)
    {
    case rock1:
        CreateRock1(ROOM,x,y);
        break;
    case rock2:
        CreateRock2(ROOM,x,y);
        break;
    case rock3:
        CreateRock3(ROOM,x,y);
        break;
    case BombRock:
        CreateBombRock(ROOM,x,y);
        break;
    case RedFire:
        CreateRedFire(ROOM,x,y);
        break;
    case BlueFire:
        CreateBlueFire(ROOM,x,y);
        break;
    case spike:
        CreateSpike(ROOM,x,y);
        break;
    case shit:
        CreateShit(ROOM,x,y);
        break;
    case MetalBlock:
        CreateMetalBlock(ROOM,x,y);
        break;
    case Isaac:
        CreateIsaac(ROOM,x,y);
        break;
    case CobWebs:
        CreateCobWebs(ROOM,x,y);
        break;
    case ShopKeeper:
        CreateShopKeeper(ROOM,x,y);
        break;
    default:
        break;
    }
}

void CreateBuffetMonster(Entity* monster, BuffetType buffetType,double vx,double vy)
{
    switch (buffetType)
    {
        case CommonBuffetHostile:
            CreateBuffetMonster1(monster,vx,vy);
            break;
        default:
            break;
    }
}

void CreateBuffetMonster1(Entity* monster,double vx, double vy)
{
    Entity* Buffet = calloc(1,sizeof(Entity));
    Buffet->type = buffet;
    Buffet->DetailType = CommonBuffetHostile;
    Buffet->attr = monster->attr;
    Buffet->ID = ID_LIBRARY++;
    Buffet->x = monster->x+monster->w/2;
    Buffet->y = monster->y+monster->h/2;
    Buffet->w = SQUARE_SIZE/5*2;
    Buffet->h = SQUARE_SIZE/5*2;
    Buffet->MoveSpeed = MONSTER_BUFFET_SPEED;
    Buffet->MoveWay = Straight;
    Buffet->vx = vx*Buffet->MoveSpeed;
    Buffet->vy = vy*Buffet->MoveSpeed;
    Buffet->IsMoveable = true;
    Buffet->IsTemporary = true;
    Buffet->DelayTime = monster->ShootRange;
    Buffet->CanHurt = true;
    Buffet->DamageValue = monster->DamageValue;
    Buffet->surface = IMG_Load("./external/image/CommonBuffetHostile.png");
    AppendEntity(&(room->entities),Buffet);
}

void CreateRock1(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = rock1;
    Barrier->ID = ID_LIBRARY++;
    Barrier->attr  = neutral;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->CanDestroy = true;
    Barrier->surface = IMG_Load("./external/image/rock1.png");
    ROOM->Squares[y][x].IsReach = false;
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateRock2(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = rock2;
    Barrier->attr  = neutral;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->CanDestroy = true;
    Barrier->surface = IMG_Load("./external/image/rock2.png");
    ROOM->Squares[y][x].IsReach = false;
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateRock3(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = rock3;
    Barrier->attr  = neutral;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->CanDestroy = true;
    Barrier->surface = IMG_Load("./external/image/rock3.png");
    ROOM->Squares[y][x].IsReach = false;
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateBombRock(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = BombRock;
    Barrier->attr  = neutral;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->CanDestroy = true;
    Barrier->surface = IMG_Load("./external/image/BombRock.png");
    ROOM->Squares[y][x].IsReach = false;
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateRedFire(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = RedFire;
    Barrier->attr  = neutral;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->CanDestroy = true;
    Barrier->CanHurt = true;
    Barrier->DamageValue = 1;
    Barrier->hp_max = 3;
    Barrier->hp = 3;
    Barrier->surface = IMG_Load("./external/image/RedFire1.png");
    Barrier->SurfaceSituation = 1;
    Barrier->surface0 = IMG_Load("./external/image/RedFirePlace.png");
    Barrier->surface1 = IMG_Load("./external/image/RedFire1.png");
    Barrier->surface2 = IMG_Load("./external/image/RedFire2.png");
    Barrier->surface3 = IMG_Load("./external/image/RedFire3.png");
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateBlueFire(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = BlueFire;
    Barrier->attr  = neutral;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->CanDestroy = true;
    Barrier->CanHurt = true;
    Barrier->DamageValue = 1;
    Barrier->surface = IMG_Load("./external/image/BlueFire1.png");
    Barrier->SurfaceSituation = 1;
    Barrier->surface1 = IMG_Load("./external/image/BlueFire1.png");
    Barrier->surface2 = IMG_Load("./external/image/BlueFire2.png");
    Barrier->surface3 = IMG_Load("./external/image/BlueFire3.png");
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateSpike(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = spike;
    Barrier->attr  = neutral;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->CanHurt = true;
    Barrier->DamageValue = 1;
    Barrier->surface = IMG_Load("./external/image/spike.png");
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateMetalBlock(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = MetalBlock;
    Barrier->attr  = neutral;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->surface = IMG_Load("./external/image/MetalBlock.png");
    ROOM->Squares[y][x].IsReach = false;
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateCobWebs(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = CobWebs;
    Barrier->attr  = neutral;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->CanDestroy = true;
    Barrier->surface = IMG_Load("./external/image/CobWebs.png");
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateIsaac(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = Isaac;
    Barrier->attr  = neutral;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->surface = IMG_Load("./external/image/Isaac.png");
    ROOM->Squares[y][x].IsReach = false;
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateShopKeeper(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = ShopKeeper;
    Barrier->attr = neutral;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->CanDestroy = true;
    Barrier->surface = IMG_Load("./external/image/ShopKeeper1.png");
    Barrier->SurfaceSituation = 1;
    Barrier->surface1 = IMG_Load("./external/image/ShopKeeper1.png");
    Barrier->surface2 = IMG_Load("./external/image/ShopKeeper2.png");
    ROOM->Squares[y][x].IsReach = false;
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateShit(Room* ROOM,int x, int y)
{
    Entity* Barrier = (Entity*)calloc(1,sizeof(Entity));
    Barrier->type = barrier;
    Barrier->DetailType = shit;
    Barrier->attr  = neutral;
    Barrier->ID = ID_LIBRARY++;
    Barrier->x = x*SQUARE_SIZE;
    Barrier->y = y*SQUARE_SIZE;
    Barrier->w = SQUARE_SIZE;
    Barrier->h = SQUARE_SIZE;
    Barrier->CanDestroy = true;
    Barrier->hp_max = 3;
    Barrier->hp = 3;
    Barrier->surface = IMG_Load("./external/image/shit0.png");
    Barrier->SurfaceSituation = 0;
    Barrier->surface1 = IMG_Load("./external/image/shit1.png");
    Barrier->surface2 = IMG_Load("./external/image/shit2.png");
    if (Barrier->x != x*SQUARE_SIZE && Barrier->y != y*SQUARE_SIZE)
    {
        ROOM->Squares[y][x].IsReach = false;
    }
    AppendEntity(&(ROOM->entities),Barrier);
}

void CreateBuffetOthers(Entity* shooter,double vx,double vy)
{
    Entity* Buffet = calloc(1,sizeof(Entity));
    Buffet->type = buffet;
    Buffet->DetailType = CommonBuffetFriendly;
    Buffet->attr = shooter->attr;
    Buffet->ID = ID_LIBRARY++;
    Buffet->x = shooter->x+shooter->w/2;
    Buffet->y = shooter->y+shooter->h/2;
    Buffet->w = SQUARE_SIZE/5*2;
    Buffet->h = SQUARE_SIZE/5*2;
    Buffet->MoveSpeed = MONSTER_BUFFET_SPEED;
    Buffet->MoveWay = Straight;
    Buffet->vx = vx*Buffet->MoveSpeed;
    Buffet->vy = vy*Buffet->MoveSpeed;
    Buffet->IsMoveable = true;
    Buffet->IsTemporary = true;
    Buffet->DelayTime = 30;
    Buffet->CanHurt = true;
    Buffet->DamageValue = shooter->DamageValue;
    Buffet->surface = IMG_Load("./external/image/CommonBuffetFriendly.png");
    AppendEntity(&(room->entities),Buffet);
}

