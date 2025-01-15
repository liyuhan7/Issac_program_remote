//
// Created by 24125 on 25-1-11.
//

#ifndef STRUCTS_H
#define STRUCTS_H

typedef enum
{
    left,
    right,
    center,
    KindsOfFacing
}Facing;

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
    StoreRoom,
    HideRoom,
    KindsOfRoom
}RoomType;

typedef enum
{
    floor,
    wall,
    hole,
    door,
    KindsOfSquare
}SquareType;

typedef struct entity {
    double x;
    double y;
    Facing facing;
    bool IsMoveable;
    MoveWay MoveWay;
    unsigned int MoveSpeed;
    bool CanShoot;
    unsigned int ShootSpeed;
    bool IsLive;
    unsigned int hp;
    unsigned int hp_max;
    bool CanHurt;
    unsigned int HurtValue;
    bool HaveShield;
    unsigned int ShieldValue;
    SDL_Surface* surface;
    struct entity *next;
}Entity;

typedef enum
{
    player,
    enemy,
    boss,
    barrier,
    tool,
    kindsOfEntities
}EntityType;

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
    struct ROOM *U;
    struct ROOM *D;
    struct ROOM *L;
    struct ROOM *R;
    
}Room;



#endif //STRUCTS_H
