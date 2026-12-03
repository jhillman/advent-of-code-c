/* Day 3, part 2 = 1929 */

#include "../../aoc.h"
#include "map.h"

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);
    struct Map *map = getMap(aoc.input);
    int answer = 0;

    if (map) {
        answer = countSquares(map, true);

        freeMap(map);
    }

    print(aoc, INT, &answer);

    return 0;
}
