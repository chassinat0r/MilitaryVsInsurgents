#ifndef TYPE_H
#define TYPE_H

typedef enum {
    MILITARY,
    INSURGENCY
} Team;

typedef enum {
    NORTH,
    EAST,
    SOUTH,
    WEST
} Direction;

typedef enum {
    NONE,
    MOVE,
    SHOOT,
    PUNCH,
    KNOCKBACK,
    FIRST_AID,
    GRENADE,
    POISON_GAS,
    SUICIDE_BOMB,
    FLAMETHROWER,
    SHIELD
} Card;

#endif
