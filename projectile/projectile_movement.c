#include "projectile.h"
#include "constants/definitions.h"

void update_movement(Projectile *projectile, char map[64][64])
{
    if (!projectile->is_active)
        return;

    switch (projectile->type) {
        case BOMB_SPLASH:
            return;
        case LASER:
            spawn_projectile((Projectile){
                .x = projectile->x + projectile->vx,
                .y = projectile->y + projectile->vy,
                .vx = projectile->vx,
                .vy = projectile->vy,
                .damage = projectile->damage,
                .lifetime = 40,
                .type = LASER,
            });
            break;
        default:
            projectile->x += projectile->vx;
            projectile->y += projectile->vy;
            break;
    }

    if (projectile->lifetime <= 0)
    {
        time_runout_event(projectile);
        return;
    }
    int target_x = projectile->x + projectile->vx;
    int target_y = projectile->y + projectile->vy;

    if (target_x < 0 || target_x >= MAP_SIZE || target_y < 0 || target_y >= MAP_SIZE)
    {
        projectile_border_event(projectile);
        return;
    }
    else if (map[target_x][target_y] == WALL_CHAR && !projectile_wall_event(projectile))
    {
        return;
    }

    projectile->x = target_x;
    projectile->y = target_y;
}