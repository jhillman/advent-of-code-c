/* Day 2, part 2 = 5623 */

#include "../../aoc.h"

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);

    FILE *inputFile = fopen(aoc.input, "r");
    int answer = 0;

    if (inputFile) {
        char waypoint;
        char pattern[] = "roygbv";
        int counts[6] = {0};
        char *color;

        while (fscanf(inputFile, "%c", &waypoint) == 1) {
            color = strchr(pattern, waypoint);

            ++counts[color - pattern];
        }

        fclose(inputFile);

        color = pattern;

        int distance = counts[color - pattern] * 6;

        color += 5;

        while (color != pattern) {
            if (counts[color - pattern] > 0) {
                distance += (counts[color - pattern] - 1) * 6;

                --color;
                distance += 5;
            } else if (--color != pattern) {
                --distance;
            }
        }

        answer = distance;
    }

    print(aoc, INT, &answer);

    return 0;
}