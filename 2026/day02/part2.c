/* Day 2, part 2 = 5623 */

#include "../../aoc.h"
#include <stdlib.h>

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);

    FILE *inputFile = fopen(aoc.input, "r");
    int answer = 0;

    if (inputFile) {
        char waypoint;
        char pattern[] = "roygbv";
        int patternLength = strlen(pattern);
        int *counts = (int *)calloc(patternLength, sizeof(int));
        char *color;

        while (fscanf(inputFile, "%c", &waypoint) == 1) {
            color = strchr(pattern, waypoint);

            ++counts[color - pattern];
        }

        fclose(inputFile);

        color = pattern;

        int distance = counts[color - pattern] * patternLength;

        color += patternLength - 1;

        while (color != pattern) {
            if (counts[color - pattern] > 0) {
                distance += (counts[color - pattern] - 1) * patternLength;

                --color;
                distance += patternLength - 1;
            } else if (--color != pattern) {
                --distance;
            }
        }

        free(counts);

        answer = distance;
    }

    print(aoc, INT, &answer);

    return 0;
}