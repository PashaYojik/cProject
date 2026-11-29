#include "projectile.h"

void render_projectiles()
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        if (!projectiles[i].is_active)
            continue;
    }
}
