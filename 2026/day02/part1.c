/* Day 2, part 1 = 3411 */

#include "../../aoc.h"

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);

    FILE *inputFile = fopen(aoc.input, "r");
    int answer = 0;

    if (inputFile) {
        char waypoint;
        char pattern[] = "roygbv";
        char *color = pattern;
        int distance = 0;

        while (fscanf(inputFile, "%c", &waypoint) == 1) {
            do {
                ++distance;

                if (!*(++color)) {
                    color = pattern;
                }
            } while (waypoint != *color);
        }

        fclose(inputFile);

        answer = distance;
    }

    print(aoc, INT, &answer);

    return 0;
}
