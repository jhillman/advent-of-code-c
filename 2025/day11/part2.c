/* Day 11, part 2 = 294053029111296 */

#include "../../aoc.h"
#include "nodes.h"

long pathCount(struct NodeData *data, struct Node *node, bool dac, bool fft) {
    int key = node->id * 100;
    key += (dac ? 1 : 0) * 10;
    key += (fft ? 1 : 0);
    
    long cached = data->cache[key];
    long paths = 0;

    if (cached >= 0) {
        return cached;
    }

    if (strcmp(node->name, "out") == 0) {
        return dac && fft ? 1 : 0;
    }

    bool dacFound = dac || strcmp(node->name, "dac") == 0;
    bool fftFound = fft || strcmp(node->name, "fft") == 0;

    for (int i = 0; i < node->connections->count; i++) {
        paths += pathCount(data, node->connections->data[i], dacFound, fftFound);
    }

    data->cache[key] = paths;

    return paths;
}

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);
    struct NodeData *data = getNodes(aoc.input);
    long answer = 0;

    if (data) {
        int cacheSize = data->count * 100 + 11;
        data->cache = (long *)calloc(cacheSize, sizeof(long));
        memset(data->cache, -1, cacheSize * sizeof(long));

        answer = pathCount(data, getNode(data, "svr"), false, false);

        freeNodes(data);
    }

    print(aoc, LONG, &answer);

    return 0;
}