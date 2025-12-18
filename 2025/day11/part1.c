/* Day 11, part 1 = 796 */

#include "../../aoc.h"
#include "nodes.h"

int pathCount(struct NodeData *data, struct Node *node) {
    int paths = 0;

    if (strcmp(node->name, "out") == 0) {
        return 1;
    }

    for (int i = 0; i < node->connections->count; i++) {
        paths += pathCount(data, node->connections->data[i]);
    }

    return paths;
}

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);
    struct NodeData *data = getNodes(aoc.input);
    int answer = 0;

    if (data) {
        answer = pathCount(data, getNode(data, "you"));

        freeNodes(data);
    }

    print(aoc, INT, &answer);

    return 0;
}