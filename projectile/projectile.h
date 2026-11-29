#ifndef PROJECTILE_H
#define PROJECTILE_H

#define MAX_PROJECTILES 1024

typedef struct Projectile Projectile;

typedef enum
{
    LASER,
    MISSILE,
    BOMB,
    RADIANT,
} Type;

typedef enum
{
    DESTROY,
    BOUNCE,
    PIERCE,
    EXPLODE
} CollisionType;

struct Projectile
{
    int is_active;

    int x, y, vx, vy;

    int damage;

    int lifetime;

    CollisionType on_collision;
};

static Projectile projectiles[MAX_PROJECTILES];

void render_projectiles();

void update_movement(Projectile *projectile, char map[64][64], int player_x, int player_y);

void spawn_projectile(Projectile projectile);

#endif