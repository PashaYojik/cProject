/*
Building on MacOS:
clang main.c file_operations.c -o dodge \
-I/opt/homebrew/opt/ncurses/include \
-L/opt/homebrew/opt/ncurses/lib \
-lncurses
*/

#include <ncurses.h>
#include <stdbool.h>
#include "definitions.h"
#include "file_operations.h"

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

    // Game cycle
    while (running)
    {
        int input = getch();

        // Handle inputs
        handle_input(input);

        draw();
        napms(50);
    }

    endwin();
    return 0;
}