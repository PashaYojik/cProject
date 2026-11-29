#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

void fake_map(char map[64][64]);
void load_map(const char *filename, char map[64][64]);
void load_progress(const char *filename, int *player_x, int *player_y);

#endif