//
// Created by 24125 on 25-1-11.
//

#ifndef STRUCTS_H
#define STRUCTS_H


typedef enum
{
    U,
    D,
    L,
    R,
    C
}Vector;

typedef enum
{
    Straight,
    KindsOfMoveWay
}MoveWay;

typedef enum
{
    InitialRoom,
    CommonRoom,
    LargeRoom,
    BossRoom,
    BonusRoom,
    CurseRoom,
    StoreRoom,
    HideRoom,
    KindsOfRoom
}RoomType;

typedef enum
{
    Floor,
    wall,
    hole,
    CommonDoor,
    KeyDoor,
    GoldenDoor,
    CurseDoor,
    StoreDoor,
    BossDoor,
    KindsOfSquare
}SquareType;

typedef enum
{
    monster,
    boss,
    barrier,
    prop,
    buffet,
    BombEntity,
    kindsOfEntities
}EntityType;

typedef enum
{
    WholeHeart,
    HalfHeart,
    SoulHeart,
    BreakHeart,
    coin,
    key,
    BombProp,
    CommonBox,
    KindsOfProp
}PropType;

typedef enum
{
    Isaac,
    ShootIsaac,
    KindsOfMonster
}MonsterType;

typedef enum
{
    friendly,
    hostile,
    neutral
}Attribute;

typedef enum
{
    straight,
    Round,
    KindsOfVisionWay
}VisionWay;

typedef struct
{
    Attribute attr;
    int x;
    int y;
    int w;
    int h;
    int vx;
    int vy;
    int ax;
    int ay;
    Vector facing;
    int MoveSpeedLimit;
    Vector ShootVector;
    int ShootSpeed;
    int ShootDelay;
    int hp;
    int hp_max;
    bool HaveSoulHeart;
    int SoulHeartValue;
    bool HaveBlackHeart;
    int BlackHeartValue;
    int DamageValue;
    int Money;
    int BombNumber;
    int BombDelay;
    int KeyNumber;
    int PickUpPropDelay;
    bool IsInvincible;
    SDL_Surface* surface;
}Player;

typedef struct entity {
    EntityType type;
    Attribute attr;
    unsigned long long ID;
    int x;
    int y;
    int w;
    int h;
    int vx;
    int vy;
    Vector facing;
    bool IsMoveable;
    MoveWay MoveWay;
    int MoveDelay;
    int MoveSpeedLimit;
    bool CanShoot;
    Vector ShootVector;
    int ShootSpeed;
    int ShootDelay;
    bool IsLive;
    int hp;
    int hp_max;
    bool IsInvincible;
    bool CanHurt;
    int DamageValue;
    bool IsTemporary;
    int DelayTime;
    VisionWay DetectWay;
    int DetectRange;
    bool HaveCondition;
    PropType Condition;
    int ConditionValue;
    PropType PropType;
    MonsterType MonsterType;
    SDL_Surface* surface;
    struct entity *next;
    struct entity *prev;
}Entity;


typedef struct entity_list
{
    Entity *head;
    Entity *tail;
}EntityList;

typedef struct
{
    SquareType type;
    int x;
    int y;
    bool IsReach;
    bool IsOpen;
    SDL_Surface* surface;
}Square;

typedef struct ROOM
{
    RoomType type;
    bool IsVisible;
    int RoomWidth;
    int RoomHeight;
    Square **Squares;
    EntityList entities;
    Square *door[8];
    int DoorNumber;
    bool bonus;
    struct ROOM *U;
    struct ROOM *D;
    struct ROOM *L;
    struct ROOM *R;
    bool IsExistMonster;
    struct ROOM *next;
}Room;

typedef struct
{
    Room* head;
    Room* tail;
}Map;


#endif //STRUCTS_H
