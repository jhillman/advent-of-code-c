#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

struct Nodes;

struct Node {
    int id;
    char name[4];
    struct Nodes *connections;
    bool visited;
};

struct Nodes {
    int capacity;
    int count;
    struct Node **data;
};

struct NodeData {
    int count;
    struct Node ****nodes;
    long *cache;
};

struct Node *addNode(struct Nodes *nodes, struct Node *node) {
    if (nodes->count == nodes->capacity) {
        nodes->capacity += 5;
        nodes->data = (struct Node **)realloc(nodes->data, nodes->capacity * sizeof(struct Node *));
    }

    nodes->data[nodes->count++] = node;

    return node;
}

struct Node *getNode(struct NodeData *data, char *name) {
    char name0 = name[0] - 'a';
    char name1 = name[1] - 'a';
    char name2 = name[2] - 'a';

    struct Node *node = data->nodes[name0][name1][name2];

    if (!node) {
        node = (struct Node *)calloc(1, sizeof(struct Node));
        node->id = ++data->count;
        strcpy(node->name, name);
        node->connections = (struct Nodes *)calloc(1, sizeof(struct Nodes));

        data->nodes[name0][name1][name2] = node;
    }

    return node;
}

struct NodeData *getNodes(char *input) {
    FILE *inputFile = fopen(input, "r");
    struct NodeData *data = NULL;

    if (inputFile) {
        data = (struct NodeData *)calloc(1, sizeof(struct NodeData));
        data->nodes = (struct Node ****)malloc(26 * sizeof(struct Node ***));

        for (int name0 = 0; name0 < 26; name0++) {
            data->nodes[name0] = (struct Node ***)malloc(26 * sizeof(struct Node **));

            for (int name1 = 0; name1 < 26; name1++) {
                data->nodes[name0][name1] = (struct Node **)calloc(26, sizeof(struct Node *));
            }
        }

        char name[4];
        struct Node *node;
        char connections[128];
        char *connection;

        while (!feof(inputFile) && fscanf(inputFile, "%[^:]: %[^\n]%*c", name, connections)) {
            node = getNode(data, name);

            connection = strtok(connections, " ");

            while (connection) {
                addNode(node->connections, getNode(data, connection));

                connection = strtok(NULL, " ");
            }
        }

        fclose(inputFile);
    }

    return data;
}

void freeNodes(struct NodeData *data) {
    for (int name0 = 0; name0 < 26; name0++) {
        for (int name1 = 0; name1 < 26; name1++) {
            for (int name2 = 0; name2 < 26; name2++) {
                if (data->nodes[name0][name1][name2]) {
                    free(data->nodes[name0][name1][name2]->connections->data);
                    free(data->nodes[name0][name1][name2]->connections);
                    free(data->nodes[name0][name1][name2]);
                }
            }
        }
    }

    if (data->cache) {
        free(data->cache);
    }
}
