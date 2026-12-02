#ifndef PROJECTILE_H
#define PROJECTILE_H

#define MAX_PROJECTILES 1024

typedef struct Projectile Projectile;

typedef enum
{
    BOUNCE,
    LASER,
    MISSILE,
    BOMB,
    BOMB_SPLASH,
    RADIANT,
} Type;

struct Projectile
{
    int is_active;

    int x, y, vx, vy;

    int damage;

    int lifetime;

    Type type;
};

extern Projectile projectiles[MAX_PROJECTILES];

void render_projectiles(int player_x, int player_y);

void update_movement(Projectile *projectile, char map[64][64]);
void update_projectiles(char map[64][64]);

void projectile_border_event(Projectile *projectile);
int projectile_wall_event(Projectile *projectile);
void time_runout_event(Projectile *projectile);

void spawn_projectile(Projectile projectile);

#endif