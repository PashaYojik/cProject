#include "file_operations.h"

void fake_map(char map[64][64])
{
    for (int i = 0; i < 64; i++)
    {
        for (int j = 0; j < 64; j++)
        {
            map[i][j] = ' ';
        }
    }

    for (int i = 4; i < 20; i++)
    {
        map[i][10] = '#';
        map[i + 10][30] = '#';
        map[50][i + 5] = '#';
    }
}