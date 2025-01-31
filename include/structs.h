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
    Jump,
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
    Library,
    KindsOfRoom
}RoomType;

typedef enum
{
    CommonDoor,
    KeyDoor,
    GoldenDoor,
    CurseDoor,
    StoreDoor,
    BossDoor,
    HideDoor,
    Portal,
    KindsOfDoor
}DoorType;

typedef enum
{
    CommonFloor,
    CurseRoomFloor,
    StoreRoomFloor,
    HideRoomFloor,
    BossRoomFloor,
    KindsOfFloor
}FloorType;

typedef enum
{
    CommonWall,
    BonusRoomWall,
    CurseRoomWall,
    StoreRoomWall,
    HideRoomWall,
    KindsOfWall
}WallType;

typedef enum
{
    Floor,
    wall,
    hole,
    Door,
    KindsOfSquare
}SquareType;

typedef enum
{
    monster,
    barrier,
    prop,
    buffet,
    BombEntity,
    boss,
    kindsOfEntity
}EntityType;

typedef enum
{
    barrier1,
    KindsOfBarrier,
}BarrierType;

typedef enum
{
    CommonBuffetFriendly,
    CommonBuffetHostile,
    KindsOfBuffet,
}BuffetType;

typedef enum
{
    CommonBomb,
    KindsOfBomb
}BombType;

typedef enum
{
    WholeHeart,
    HalfHeart,
    SoulHeart,
    BlackHeart,
    coin,
    key,
    BombProp,
    CommonBox,
    KindsOfPassiveProp,
    YumHeart,
    KindsOfActiveProp,
}PropType;

typedef enum
{
    Gaper,
    ShootGaper,
    CommonFly,
    RedFly,
    Pooter,
    FrowningGaper,
    Mulligan,
    KindsOfMonster
}MonsterType;

typedef enum
{
    friendly,
    hostile,
    neutral,
    active,
    passive
}Attribute;

typedef enum
{
    straight,
    Round,
    KindsOfVisionWay
}VisionWay;

typedef enum
{
    Monstro,
    KindsOfBoss
}BossType;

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
    int DetailType;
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
    int MoveSpeed;
    bool CanFly;
    bool CanShoot;
    Vector ShootVector;
    int ShootSpeed;
    int ShootDelay;
    bool IsLive;
    int hp;
    int hp_max;
    bool IsInvincible;
    int InvincibleTime;
    bool CanHurt;
    int DamageValue;
    bool IsTemporary;
    int DelayTime;
    VisionWay DetectWay;
    int DetectRange;
    bool HaveCondition;
    PropType Condition;
    int ConditionValue;
    int SkillDelay;
    SDL_Surface* surface;
    int SurfaceSituation;
    SDL_Surface* surface0;
    SDL_Surface* surface1;
    SDL_Surface* surface2;
    SDL_Surface* surface3;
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
    int DetailType;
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
