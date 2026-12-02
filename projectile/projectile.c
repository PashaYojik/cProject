#include "projectile.h"

Projectile projectiles[MAX_PROJECTILES];

void update_projectiles(char map[64][64])
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        Projectile *projectile = &projectiles[i];
        if (!projectile->is_active)
            continue;

        if (projectile->lifetime <= 0)
        {
            time_runout_event(projectile);
            continue;
        } else {
            projectile->lifetime--;
        }

        update_movement(projectile, map);
    }
}