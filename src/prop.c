#include "common.h"
#include "prop.h"

extern Player* player;
extern Room* room;
extern unsigned long long ID_LIBRARY;

void CreateProp(PropType PropType,Room* ROOM,int x,int y)
{
    switch (PropType)
    {
        case -1:
            CreateProp(rand() % KindsOfProp,ROOM,x,y);
            return;
        case CommonBox:
            CreateCommonBox(ROOM,x,y);
            break;
        case WholeHeart:
            CreateWholeHeart(ROOM,x,y);
            break;
        case HalfHeart:
            CreateHalfHeart(ROOM,x,y);
            break;
        case SoulHeart:
            CreateSoulHeart(ROOM,x,y);
            break;
        case BlackHeart:
            CreateBlackHeart(ROOM,x,y);
            break;
        case coin:
            CreateCoin(ROOM,x,y);
            break;
        case key:
            CreateKey(ROOM,x,y);
            break;
        case BombProp:
            CreateBombProp(ROOM,x,y);
            break;
        default:
            break;
    }
}

void BlackHeartBlast()
{
    Entity* target = room->entities.head;
    while (target != NULL)
    {
        if (target -> type == monster)
        {
            target->hp -= 40;
        }
        target = target->next;
    }
}

void FlagCondition(Entity* prop)
{
    prop->HaveCondition = true;
    prop->Condition = coin;
    switch (prop->DetailType)
    {
    case WholeHeart:
        prop->ConditionValue = 3;
        break;
    case HalfHeart:
        prop->ConditionValue = 2;
        break;
    case SoulHeart:
        prop->ConditionValue = 3;
        break;
    case BombProp:
        prop->ConditionValue = 3;
        break;
    case key:
        prop->ConditionValue = 3;
        break;
    default:
        break;
    }
}

void CreateWholeHeart(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = WholeHeart;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = IMG_Load("./external/image/WholeHeart.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateHalfHeart(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = HalfHeart;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = IMG_Load("./external/image/HalfHeart.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateSoulHeart(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = SoulHeart;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = IMG_Load("./external/image/SoulHeart.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateBlackHeart(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = BlackHeart;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = IMG_Load("./external/image/BlackHeart.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCoin(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = coin;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = IMG_Load("./external/image/CoinEntity.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateKey(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = key;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = IMG_Load("./external/image/KeyEntity.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateBombProp(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = BombProp;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = IMG_Load("./external/image/BombProp.png");
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
}

void CreateCommonBox(Room* ROOM,int x,int y)
{
    Entity* Prop = (Entity*)calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> DetailType = CommonBox;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    Prop->surface = IMG_Load("./external/image/CommonBox.png");
    AppendEntity(&ROOM->entities, Prop);
}