#include <stdlib.h>
#include <stdbool.h>

struct Map {
    int width;
    int height;
    char **data;
};

struct Map *getMap(char *input) {
    FILE *inputFile = fopen(input, "r");
    struct Map *map = NULL;

    if (inputFile) {
        char c;
        map = (struct Map *)calloc(1, sizeof(struct Map));

        while (!feof(inputFile)) {
            c = fgetc(inputFile);

            if (c == '\n' || feof(inputFile)) {
                ++map->height;
            }

            if (!map->height) {
                ++map->width;
            }
        }

        fseek(inputFile, 0, SEEK_SET);

        map->data = (char **)calloc(map->height, sizeof(char *));

        for (int y = 0; y < map->height; y++) {
            map->data[y] = (char *)calloc(map->width, sizeof(char));

            for (int x = 0; x < map->width; x++) {
                map->data[y][x] = fgetc(inputFile);
            }

            fgetc(inputFile); // \n
        }

        fclose(inputFile);
    }

    return map;
}

int countSquares(struct Map *map, bool rotated) {
    int count = 0;

    for (int row = 0; row < map->height - 1; row++) {
        for (int left = 0; left < map->width; left++) {
            if (map->data[row][left] == '#') {
                for (int right = left + 1; right < map->width; right++) {
                    int maxRotation = rotated ? map->height - row - 1 : 0;
                    for (int rotation = 0; rotation <= maxRotation; rotation++) {
                        if (map->data[row + rotation][right] == '#' && 
                            left - rotation >= 0 &&
                            row + rotation + right - left < map->height) {
                            int size = right - left;

                            if (map->data[row + size][left - rotation] == '#' && 
                                map->data[row + rotation + size][right - rotation] == '#') {
                                ++count;
                            }
                        }
                    }
                }
            }
        }
    }

    return count;
}

void freeMap(struct Map * map) {
    for (int y = 0; y < map->height; y++) {
        free(map->data[y]);
    }

    free(map->data);
    free(map);
}