#include "projectile.h"

void spawn_projectile(Projectile projectile)
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        if (!projectiles[i].is_active)
        {
            projectiles[i] = projectile;
            projectiles[i].is_active = 1;
            return;
        }
    }
}