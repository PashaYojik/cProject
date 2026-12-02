/*
Notes for self:
Building on MacOS:
clang main.c file/file_operations.c projectile/projectile.c \
projectile/projectile_movement.c projectile/projectile_event.c \
projectile/projectile_render.c projectile/projectile_spawn.c \
enemy/enemy.c -o dodge \
-I. \
-I/opt/homebrew/opt/ncurses/include \
-L/opt/homebrew/opt/ncurses/lib \
-lncurses
*/

#include <ncurses.h>
#include <stdbool.h>
#include "constants/definitions.h"
#include "enemy/enemy.h"
#include "file/file_operations.h"
#include "projectile/projectile.h"

char map[64][64] = {};

// Player stats
int player_HP = 100;
int player_ADRENALINE = 0;

// Player pos
int player_x = 2;
int player_y = 2;

// Game
bool running = true;

int get_color_index(char tile)
{
    switch (tile)
    {
    case PLAYER_CHAR:
        return 1; // Player color
    case WALL_CHAR:
        return 2; // Wall color
    case ENEMY_CHAR:
        return 3; // Enemy color
    case DOOR_CHAR:
        return 4; // Door color
    case BORDER_HORIZONTAL_CHAR:
    case BORDER_VERTICAL_CHAR:
        return 5; // Border color
    default:
        return 6; // Invalid color
    }
}

// Draw everything basically
void draw()
{
    clear();

    // Define colors, everything with black background ofc
    init_pair(1, COLOR_BLUE, COLOR_BLACK);    // Player
    init_pair(2, COLOR_RED, COLOR_BLACK);     // Wall
    init_pair(3, COLOR_GREEN, COLOR_BLACK);   // Enemy
    init_pair(4, COLOR_YELLOW, COLOR_BLACK);  // Door
    init_pair(5, COLOR_MAGENTA, COLOR_BLACK); // Border
    init_pair(6, COLOR_WHITE, COLOR_BLACK);   // Invalid color | Instructions
    int orange_color = COLOR_YELLOW;
    if (COLORS > 208)
    {
        orange_color = 208;
    }
    else if (can_change_color() && COLORS > 8)
    {
        init_color(8, 1000, 500, 0);
        orange_color = 8;
    }
    init_pair(7, orange_color, COLOR_BLACK);

    // Draw the map

    // Visible area
    int idxLeft = player_x - WINDOW_WIDTH / 2;
    int idxTop = player_y - WINDOW_HEIGHT / 2;
    int idxRight = player_x + WINDOW_WIDTH / 2;
    int idxBottom = player_y + WINDOW_HEIGHT / 2;
    // Draw shit
    for (int x = idxLeft; x < idxRight; x++)
    {
        for (int y = idxTop; y < idxBottom; y++)
        {
            // If within the bounds draw the tile
            if (x >= 0 && x < 64 && y >= 0 && y < 64)
            {
                char tile = map[x][y];
                attron(COLOR_PAIR(get_color_index(tile)));
                mvaddch(y - idxTop, x - idxLeft, tile);
                attroff(COLOR_PAIR(get_color_index(tile)));
            }
            // Draw borders otherwise
            else if ((x == -1 || x == 64) && (y >= -1 && y <= 64))
            {
                attron(COLOR_PAIR(get_color_index(BORDER_VERTICAL_CHAR)));
                mvaddch(y - idxTop, x - idxLeft, BORDER_VERTICAL_CHAR);
                attroff(COLOR_PAIR(get_color_index(BORDER_VERTICAL_CHAR)));
            }
            else if ((y == -1 || y == 64) && (x >= -1 && x <= 64))
            {
                attron(COLOR_PAIR(get_color_index(BORDER_HORIZONTAL_CHAR)));
                mvaddch(y - idxTop, x - idxLeft, BORDER_HORIZONTAL_CHAR);
                attroff(COLOR_PAIR(get_color_index(BORDER_HORIZONTAL_CHAR)));
            }
            // Or straight up a space
            else
            {
                mvaddch(y - idxTop, x - idxLeft, ' ');
            }
        }
    }

    render_projectiles(player_x, player_y);

    // Draw game boundaries
    attron(COLOR_PAIR(6));
    for (int x = 0; x < WINDOW_WIDTH; x++)
    {
        mvaddch(0, x, BORDER_HORIZONTAL_CHAR);
        mvaddch(WINDOW_HEIGHT - 1, x, BORDER_HORIZONTAL_CHAR);
    }
    for (int y = 0; y < WINDOW_HEIGHT; y++)
    {
        mvaddch(y, 0, BORDER_VERTICAL_CHAR);
        mvaddch(y, WINDOW_WIDTH - 1, BORDER_VERTICAL_CHAR);
    }
    // Draw instructions
    mvprintw(WINDOW_HEIGHT + 1, 0, "WASD - Move | Q - Quit");
    attroff(COLOR_PAIR(6));

    // Draw player
    attron(COLOR_PAIR(get_color_index(PLAYER_CHAR)));
    mvaddch(WINDOW_HEIGHT / 2, WINDOW_WIDTH / 2, PLAYER_CHAR);
    attroff(COLOR_PAIR(get_color_index(PLAYER_CHAR)));

    refresh();
}

void damage(int amount)
{
    if (player_ADRENALINE == 100)
    {
        player_ADRENALINE = 0;
    }
    else
    {
        player_HP -= amount;
        if (player_HP < 0)
        {
            player_HP = 0;
        }
    }
}

// Move, but only if able to
void move_player(int dx, int dy)
{
    int posX = player_x + dx;
    int posY = player_y + dy;

    if (posX < 0 || posX >= 64 || posY < 0 || posY >= 64)
    {
        return;
    }
    if (map[posX][posY] == WALL_CHAR)
    {
        return;
    }
    player_x += dx;
    player_y += dy;
}

// Handle inputs alltogether
void handle_input(int input)
{
    switch (input)
    {
    case 'w':
    case 'W':
        move_player(0, -1);
        break;
    case 's':
    case 'S':
        move_player(0, 1);
        break;
    case 'a':
    case 'A':
        move_player(-1, 0);
        break;
    case 'd':
    case 'D':
        move_player(1, 0);
        break;
    case 'q':
    case 'Q':
        running = false;
        break;
    default:
        break;
    }
}

static void spawn_example_projectiles()
{
    Projectile examples[] = {
        {.x = 6, .y = 4, .vx = 1, .vy = 0, .damage = 5, .lifetime = 160, .type = BOUNCE},
        {.x = 6, .y = 6, .vx = 1, .vy = 0, .damage = 5, .lifetime = 120, .type = LASER},
        {.x = 6, .y = 8, .vx = 0, .vy = 1, .damage = 10, .lifetime = 80, .type = MISSILE},
        {.x = 10, .y = 12, .damage = 10, .lifetime = 100, .type = BOMB},
        {.x = 12, .y = 6, .damage = 1, .lifetime = 40, .type = BOMB_SPLASH},
        {.x = 14, .y = 14, .vx = 1, .vy = 0, .damage = 4, .lifetime = 120, .type = RADIANT},
    };

    for (size_t i = 0; i < sizeof(examples) / sizeof(examples[0]); i++)
        spawn_projectile(examples[i]);
}

static const EnemyProjectileSpec first_volley[] = {
    {.vx = -1, .vy = -1, .damage = 5, .lifetime = 80, .type = MISSILE},
    {.vx = -1, .vy = 0, .damage = 5, .lifetime = 80, .type = MISSILE},
    {.vx = 0, .vy = -1, .damage = 5, .lifetime = 80, .type = MISSILE},
};

static const EnemyProjectileSpec second_volley[] = {
    {.vx = 1, .vy = 1, .damage = 8, .lifetime = 70, .type = BOUNCE},
    {.vx = -1, .vy = 1, .damage = 8, .lifetime = 70, .type = BOUNCE},
};

static const EnemyProjectileSpec final_volley[] = {
    {.vx = 0, .vy = -1, .damage = 4, .lifetime = 90, .type = MISSILE},
    {.vx = 1, .vy = 0, .damage = 4, .lifetime = 90, .type = MISSILE},
    {.vx = 0, .vy = 1, .damage = 4, .lifetime = 90, .type = MISSILE},
    {.vx = -1, .vy = 0, .damage = 4, .lifetime = 90, .type = MISSILE},
};

static const EnemyPatternStep example_pattern_steps[] = {
    {.projectiles = first_volley, .projectile_count = 3, .wait_frames = 20},
    {.projectiles = second_volley, .projectile_count = 2, .wait_frames = 30},
    {.projectiles = final_volley, .projectile_count = 4, .wait_frames = 50},
};

static const EnemyPattern example_pattern = {
    .steps = example_pattern_steps,
    .step_count = sizeof(example_pattern_steps) / sizeof(example_pattern_steps[0]),
};

static int spawn_example_enemy()
{
    Enemy enemy = {
        .x = 24,
        .y = 15,
        .pattern = &example_pattern,
    };

    return spawn_enemy(enemy, map);
}

// Game loop and setup
int main()
{
    // Setup
    initscr();
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    curs_set(0);

    // Color
    start_color();

    // Fill with spaces and throw in some walls for testing purposes
    fake_map(map);
    if (!spawn_example_enemy())
    {
        endwin();
        return 1;
    }
    spawn_example_projectiles();

    // Game cycle
    while (running)
    {
        int input = getch();

        // Handle inputs
        handle_input(input);

        update_enemies();
        update_projectiles(map);
        draw();
        napms(50);
    }

    endwin();
    return 0;
}