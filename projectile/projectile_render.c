#include "projectile.h"
#include "constants/definitions.h"
#include <ncurses.h>

static char projectile_symbol(Type type, int vx, int vy)
{
    switch (type)
    {
    case BOUNCE:
        return '*';
    case LASER:
        if (vx == vy && vx != 0) {
            return '\\';
        } else if (vx != vy && vx != 0 && vy != 0) {
            return '/';
        } else if (vx != 0) {
            return '-';
        } else {
            return '|';
        }
    case MISSILE:
        if (vx > 0) {
            return '>';
        } else if (vx < 0) {
            return '<';
        } else if (vy > 0) {
            return 'V';
        } else {
            return '^';
        }
    case BOMB:
        return 'o';
    case BOMB_SPLASH:
        return '%';
    case RADIANT:
        return '+';
    default:
        return '?';
    }
}

void render_projectiles(int player_x, int player_y)
{
    int idx_left = player_x - WINDOW_WIDTH / 2;
    int idx_top = player_y - WINDOW_HEIGHT / 2;

    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        if (!projectiles[i].is_active)
            continue;

        int screen_x = projectiles[i].x - idx_left;
        int screen_y = projectiles[i].y - idx_top;
        if (screen_x < 0 || screen_x >= WINDOW_WIDTH ||
            screen_y < 0 || screen_y >= WINDOW_HEIGHT)
            continue;

        // Special color for bomb splash
        int color_pair = projectiles[i].type == BOMB_SPLASH ? 7 : 2;
        attron(COLOR_PAIR(color_pair));
        mvaddch(screen_y, screen_x, projectile_symbol(projectiles[i].type, projectiles[i].vx, projectiles[i].vy));
        attroff(COLOR_PAIR(color_pair));
    }
}
