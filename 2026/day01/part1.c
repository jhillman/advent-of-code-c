/* Day 1, part 1 = 125968030 */

#include "../../aoc.h"
#include "things.h"

int compare(const void *a, const void *b) {
    const struct ThingInfo *thingInfo1 = (const struct ThingInfo *)a;
    const struct ThingInfo *thingInfo2 = (const struct ThingInfo *)b;

    return thingInfo2->count - thingInfo1->count;
}

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);
    int answer = getIdProduct(aoc.input);

    print(aoc, INT, &answer);

    return 0;
}
