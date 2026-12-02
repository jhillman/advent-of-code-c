/* Day 1, part 2 = 40129375 */

#include "../../aoc.h"
#include "things.h"

int compare(const void *a, const void *b) {
    const struct ThingInfo *thingInfo1 = (const struct ThingInfo *)a;
    const struct ThingInfo *thingInfo2 = (const struct ThingInfo *)b;

    if (thingInfo1->count == 0) {
        return 1;
    }

    if (thingInfo2->count == 0) {
        return -1;
    }

    return thingInfo1->count - thingInfo2->count;
}

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);
    int answer = getIdProduct(aoc.input);

    print(aoc, INT, &answer);

    return 0;
}
