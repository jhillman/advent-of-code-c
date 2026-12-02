#include <stdlib.h>
#include <stdbool.h>

struct ThingInfo {
	int id;
	int count;
};

int compare(const void *a, const void *b);

int getIdProduct(char *input) {
    FILE *inputFile = fopen(input, "r");
    long product = 0;

    if (inputFile) {
        int id;
        struct ThingInfo info[1000] = {{0, 0}};

        while (fscanf(inputFile, "%d", &id) == 1) {
        	info[id].id = id;
            ++info[id].count;
        }

        qsort(info, 1000, sizeof(struct ThingInfo), compare);

        fclose(inputFile);

        product = info[0].id * info[1].id * info[2].id;
    }

    return product;
}
