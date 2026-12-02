#include "projectile.h"
#include <stdlib.h>

void projectile_border_event(Projectile *projectile)
{
    switch (projectile->type)
    {
    case BOUNCE:
        projectile->vx = -projectile->vx;
        projectile->vy = -projectile->vy;
        break;
    default:
        projectile->is_active = 0;
        break;
    }
}

int projectile_wall_event(Projectile *projectile)
{
    switch (projectile->type)
    {
    case BOUNCE:
        projectile->vx = -projectile->vx;
        projectile->vy = -projectile->vy;
        return 0;
    case LASER:
        return 1;
    default:
        projectile->is_active = 0;
        return 0;
    }
}

void time_runout_event(Projectile *projectile)
{
    projectile->is_active = 0;
    switch (projectile->type)
    {
    case BOMB:
        for (int dx = -1; dx <= 1; dx++)
        {
            for (int dy = -1; dy <= 1; dy++)
            {
                Projectile splash = {
                    .x = projectile->x + dx,
                    .y = projectile->y + dy,
                    // The further away from the center, the less damage it does
                    .damage = 3 - abs(dx) - abs(dy),
                    // The further away from the center, the less lifetime it deserves
                    .lifetime = 6 - abs(dx) * 2 - abs(dy) * 2,
                    .type = BOMB_SPLASH,
                };
                spawn_projectile(splash);
            }
        }
    default:
        break;
    }
}
