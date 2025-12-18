/* Day 12, part 1 = 487 */

#include "../../aoc.h"
#include <stdlib.h>

enum Flip {
    HORIZONTAL,
    VERTICAL
};

enum ROTATE {
    LEFT,
    RIGHT
};

struct Shape {
    char row1[4];
    char row2[4];
    char row3[4];
    int area;
};

struct Shape flip(struct Shape shape, enum Flip flip) {
    char row[4];
    char part;

    switch (flip) {
    case HORIZONTAL:
        part = shape.row1[0];
        shape.row1[0] = shape.row1[2];
        shape.row1[2] = part;

        part = shape.row2[0];
        shape.row2[0] = shape.row2[2];
        shape.row2[2] = part;

        part = shape.row3[0];
        shape.row3[0] = shape.row3[2];
        shape.row3[2] = part;
        break;
    case VERTICAL:
        strcpy(row, shape.row1);
        strcpy(shape.row1, shape.row3);
        strcpy(shape.row3, row);
        break;
    }

    return shape;
}

struct Shape rotate(struct Shape shape, enum ROTATE rotate) {
    char row1[4];
    char row2[4];
    char row3[4];

    switch (rotate) {
    case RIGHT:
        row1[0] = shape.row3[0];
        row1[1] = shape.row2[0];
        row1[2] = shape.row1[0];

        row2[0] = shape.row3[1];
        row2[1] = shape.row2[1];
        row2[2] = shape.row1[1];

        row3[0] = shape.row1[2];
        row3[1] = shape.row2[2];
        row3[2] = shape.row3[2];
        break;
    case LEFT:
        row1[0] = shape.row3[2];
        row1[1] = shape.row2[2];
        row1[2] = shape.row1[2];

        row2[0] = shape.row3[1];
        row2[1] = shape.row2[1];
        row2[2] = shape.row1[1];

        row3[0] = shape.row1[0];
        row3[1] = shape.row2[0];
        row3[2] = shape.row3[0];
        break;
    }

    row1[3] = '\0';
    row2[3] = '\0';
    row3[3] = '\0';

    strcpy(shape.row1, row1);
    strcpy(shape.row2, row2);
    strcpy(shape.row3, row3);

    return shape;
}

void printShape(struct Shape shape) {
    printf("%s\n", shape.row1);
    printf("%s\n", shape.row2);
    printf("%s\n\n", shape.row3);
}

struct Region {
    int width;
    int height;
    int shapeCounts[6];
};

struct Regions {
    int count;
    int capacity;
    struct Region *data;
};

void addRegion(struct Regions *regions, struct Region region) {
    if (regions->count == regions->capacity) {
        regions->capacity += 5;
        regions->data = (struct Region *)realloc(regions->data, regions->capacity * sizeof(struct Region));
    }

    regions->data[regions->count++] = region;
}

struct PresentsData {
    struct Shape shapes[6];
    struct Regions *regions;
};

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);

    FILE *inputFile = fopen(aoc.input, "r");
    int answer = 0;

    if (inputFile) {
        struct PresentsData *data = (struct PresentsData *)calloc(1, sizeof(struct PresentsData));
        char part;
        char *shape;
        struct Region region;
        int regions = 0;

        data->regions = (struct Regions *)calloc(1, sizeof(struct Regions));

        for (int i = 0; i < 6; i++) {
            fscanf(inputFile, "%*d:\n");

            for (int j = 0; j < 9; j++) {
                switch (j) {
                case 0:
                    shape = data->shapes[i].row1;
                    break;
                case 3:
                    shape = data->shapes[i].row2;
                    fgetc(inputFile);
                    break;
                case 6:
                    shape = data->shapes[i].row3;
                    fgetc(inputFile);
                    break;
                }

                fscanf(inputFile, "%c", &part);

                data->shapes[i].area += part == '#' ? 1 : 0;

                *shape++ = part;
            }
        }

        while (fscanf(inputFile, "%dx%d: ", &region.width, &region.height) == 2) {
            for (int i = 0; i < 6; i++) {
                fscanf(inputFile, "%d", &region.shapeCounts[i]);
            }

            addRegion(data->regions, region);
        }

        fclose(inputFile);

        for (int i = 0; i < data->regions->count; i++) {
            int areaNeeded = 0;

            for (int j = 0; j < 6; j++) {
                areaNeeded += data->shapes[j].area * data->regions->data[i].shapeCounts[j];
            }

            // it is enough to just see if the available area could contain the area of the shapes
            if (areaNeeded < data->regions->data[i].width * data->regions->data[i].height) {
                ++regions;
            }
        }


        answer = regions;

        free(data->regions->data);
        free(data->regions);
        free(data);
    }

    print(aoc, INT, &answer);

    return 0;
}