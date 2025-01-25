#include "common.h"
#include "prop.h"

extern Player* player;
extern Room* room;
extern unsigned long long ID_LIBRARY;

void CreateProp(Room* ROOM,int x,int y)
{
    Entity* Prop = calloc(1, sizeof(Entity));
    Prop -> type = prop;
    Prop -> ID = ID_LIBRARY++;
    Prop -> x = x*SQUARE_SIZE;
    Prop -> y = y*SQUARE_SIZE;
    Prop -> w = SQUARE_SIZE;
    Prop -> h = SQUARE_SIZE;
    if (ROOM->type == StoreRoom)
    {
        Prop-> PropType = rand() % 3;
    }else
    {
        Prop-> PropType = rand() % KindsOfProp;
    }
    switch (Prop -> PropType)
    {
        case WholeHeart:
            Prop->surface = IMG_Load("./external/image/WholeHeart.png");
            break;
        case HalfHeart:
            Prop->surface = IMG_Load("./external/image/HalfHeart.png");
            break;
        case SoulHeart:
            Prop->surface = IMG_Load("./external/image/SoulHeart.png");
            break;
        case BreakHeart:
            Prop->surface = IMG_Load("./external/image/BlackHeart.png");
            break;
        case coin:
            Prop->surface = IMG_Load("./external/image/CoinEntity.png");
            break;
        case BombProp:
            Prop->surface = IMG_Load("./external/image/BombEntity.png");
            break;
        case key:
            Prop->surface = IMG_Load("./external/image/KeyEntity.png");
            break;
        case CommonBox:
            Prop->surface = IMG_Load("./external/image/CommonBox.png");
            break;
        default:
            break;
    }
    if (ROOM -> type == StoreRoom)
    {
        FlagCondition(Prop);
    }
    AppendEntity(&ROOM->entities, Prop);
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
    switch (prop->PropType)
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