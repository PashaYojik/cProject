#include "projectile.h"
#include "definitions.h"

void update_movement(Projectile *projectile, char map[64][64])
{
    int target_x = projectile->x + projectile->vx;
    int target_y = projectile->y + projectile->vy;

    // If collides with some shi handle it according to the CollisionType

    if (target_x < 0 || target_x >= MAP_SIZE || target_y < 0 || target_y >= MAP_SIZE)
    {
        switch (projectile->on_collision)
        {
        case BOUNCE:
            projectile->vx = -projectile->vx;
            projectile->vy = -projectile->vy;
            break;
        case EXPLODE:
            projectile->is_active = 0;
            break;
        }
    }
    else if (map[target_x][target_y] == '#')
    {
        switch (projectile->on_collision)
        {
        case DESTROY:
            projectile->is_active = 0;
            break;
        case BOUNCE:
            projectile->vx = -projectile->vx;
            projectile->vy = -projectile->vy;
            break;
        case PIERCE:
            break;
        case EXPLODE:
            projectile->is_active = 0;
            break;
        }
    }
    projectile->x = target_x;
    projectile->y = target_y;
}