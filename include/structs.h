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
    Round,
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
    EndRoom,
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
    CommonFloor1,
    CommonFloor2,
    CommonFloor3,
    KindsOfFloor
}FloorType;

typedef enum
{
    CommonWall,
    BonusRoomWall,
    CurseRoomWall,
    StoreRoomWall,
    HideRoomWall,
    CommonWall1,
    CommonWall2,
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
    rock1,
    rock2,
    rock3,
    BombRock,
    spike,
    RedFire,
    BlueFire,
    shit,
    MetalBlock,
    CobWebs,
    ShopKeeper,
    Isaac,
    KindsOfBarrier,
}BarrierType;

typedef enum
{
    CommonBuffetFriendly,
    CommonBuffetHostile,
    BloodBuffet,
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
    coin,
    key,
    BombProp,
    BlackHeart,
    CommonBox,
    RedBox,
    GoldenBox,
    KindsOfPassivePropCommon,
    BrotherBobby,
    CricketHead,
    HaloOfFiles,
    WoodenSpoon,
    SadOnion,
    MartyrBlood,
    LittleMushroom,
    MagicMushroom,
    Mark,
    Pentagram,
    YumHeart,
    GuppyPaw,
    DeathBook,
    KindsOfPropSpecial,
    Fool,
    Empress,
    Emperor,
    Hierophant,
    Lovers,
    Justice,
    Pill,
    KindsOfCard,
    MysteriousCandy,
    SwallowCoin,
    BlindRage,
    Callus,
    Cbook,
    KindsOfDecoration,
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
    Clotty,
    Hopper,
    Trite,
    Spider,
    LongLegsSpider,
    BabyLongLegs,
    Sack,
    Boil,
    Maggot,
    Charger,
    Maw,
    Host,
    Dip,
    Squirt,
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
    Monstro,
    FlyDuke,
    Gurdy,
    KindsOfBoss
}BossType;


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
    int angle;
    int radius;
    int MoveDelay;
    int MoveSpeed;
    bool CanFly;
    bool CanShoot;
    Vector ShootVector;
    int ShootSpeed;
    int ShootDelay;
    int ShootRange;
    bool IsLive;
    int hp;
    int hp_max;
    bool IsInvincible;
    int InvincibleTime;
    bool CanHurt;
    int DamageValue;
    bool IsTemporary;
    int DelayTime;
    bool IsFree;
    int DetectWay;
    int DetectRange;
    bool HaveCondition;
    PropType Condition;
    int chargeValue;
    int ConditionValue;
    int SkillDelay;
    bool CanDestroy;
    SDL_Surface* surface;
    int SurfaceSituation;
    int SurfaceSwitchDelay;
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

#define SYNERGY_TRIPLE_BLOOD    (1u << 0)
#define SYNERGY_FUNGI_OVERDRIVE (1u << 1)
#define SYNERGY_DARK_PACT       (1u << 2)
#define SYNERGY_SWARM_LORD      (1u << 3)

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
    bool CanFly;
    Vector ShootVector;
    int ShootSpeed;
    int ShootDelay;
    int ShootRange;
    BuffetType BuffetType;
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
    unsigned int SynergyFlags;
    unsigned int PassiveMask;
    EntityList props;
    Entity* PlayerProp;
    Entity* PlayerCard;
    Entity* PlayerTrinket;
    SDL_Surface* surface;
    SDL_Surface* surfaceR;
    SDL_Surface* surfaceL;
}Player;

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
    bool IsVisited;
    bool HasGridPos;
    int GridX;
    int GridY;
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
